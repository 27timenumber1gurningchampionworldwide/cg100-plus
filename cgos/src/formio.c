/* V210FORMS: one way to talk to a form (formio.h). Here: which engine a call goes to, the text of a value as an expression, and what an
   engine finds while such a call is at work. What each engine does with the calls is at the end of its own file. */
#include "formio.h"
#include "os.h"
#include "eval.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool fio_on;
expr_t *fio_typed;
char const *fio_text;
char fio_err[3][80];
int fio_err_field = -1;
static int now = -1;                    /* the engine that has a form open */
static bool only_read;                  /* FIO_HERE */
static bool solved;                     /* the answers are of the values as they are now: after a refusal there are none, whatever an engine had begun */
static uint8_t keys_given;

//--- Calls --------------------------------------------------------------------------------------------

static int call(int engine, int op, fio_arg_t *q)
{
    bool const was = fio_on;
    fio_on = op != FIO_SHOW_;
    keys_given = 0;
    int r = engine == FIO_SCI ? sci_io(op, q) : 0;
    fio_on = was;
    return r;
}
static void no_error(void) { memset(fio_err, 0, sizeof fio_err); fio_err_field = -1; }

int fio_count(int engine) { return call(engine, FIO_COUNT_, NULL); }
bool fio_title(int id, char *t, int size)
{
    t[0] = 0;
    return FIO_N(id) < fio_count(FIO_ENGINE(id)) && call(FIO_ENGINE(id), FIO_TITLE_, &(fio_arg_t){ .i = FIO_N(id), .t = t, .size = size }) && t[0];
}
bool fio_show(int id) { fio_close(); return call(FIO_ENGINE(id), FIO_SHOW_, &(fio_arg_t){ .i = FIO_N(id) }); }

bool fio_open(int id, int how)
{
    fio_close();
    no_error();
    if(id < 0 || FIO_ENGINE(id) >= FIO_ENGINES || !call(FIO_ENGINE(id), FIO_OPEN_, &(fio_arg_t){ .i = FIO_N(id), .k = how })) return false;
    now = FIO_ENGINE(id);
    solved = only_read = how == FIO_HERE;
    return true;
}
void fio_close(void)
{
    int const e = now;
    now = -1;
    if(e >= 0) call(e, FIO_CLOSE_, NULL);
}
static int ask(int op, fio_arg_t *q) { return now < 0 ? 0 : call(now, op, q); }
static int change(int op, fio_arg_t *q) { no_error(); solved = only_read; return now < 0 || only_read ? 0 : call(now, op, q); }

int fio_fields(void) { return ask(FIO_FIELDS_, NULL); }
bool fio_field(int i, fio_field_t *f)
{
    memset(f, 0, sizeof *f);
    f->lo = f->hi = NAN;
    return i >= 0 && i < fio_fields() && ask(FIO_FIELD_, &(fio_arg_t){ .i = i, .p = f });
}
static bool words(int op, int i, int k, char *t, int size)
{
    fio_field_t f;
    t[0] = 0;
    return fio_field(i, &f) && k >= 0 && k < (op == FIO_OPTION_ ? f.options : f.units) && ask(op, &(fio_arg_t){ .i = i, .k = k, .t = t, .size = size });
}
bool fio_option(int i, int k, char *t, int size) { return words(FIO_OPTION_, i, k, t, size); }
bool fio_unit(int i, int k, char *t, int size) { return words(FIO_UNIT_, i, k, t, size); }
bool fio_set(int i, char const *text) { return i >= 0 && i < fio_fields() && change(FIO_SET_, &(fio_arg_t){ .i = i, .s = text }); }
bool fio_set_unit(int i, int k)
{
    fio_field_t f;
    return fio_field(i, &f) && k >= 0 && k < f.units && change(FIO_SET_UNIT_, &(fio_arg_t){ .i = i, .k = k });
}
bool fio_get(int i, char *t, int size) { t[0] = 0; return i >= 0 && i < fio_fields() && ask(FIO_GET_, &(fio_arg_t){ .i = i, .t = t, .size = size }); }

bool fio_solve(void) { return (solved = change(FIO_SOLVE_, NULL)); }
int fio_answers(void) { return solved ? ask(FIO_ANSWERS_, NULL) : 0; }
bool fio_answer(int i, fio_answer_t *a)
{
    memset(a, 0, sizeof *a);
    a->v = NAN;
    return i >= 0 && i < fio_answers() && ask(FIO_ANSWER_, &(fio_arg_t){ .i = i, .p = a });
}
int fio_lines(void) { return !solved ? 0 : ask(FIO_LINES_, NULL); }
bool fio_line(int i, fio_line_t *l)
{
    memset(l, 0, sizeof *l);
    return i >= 0 && i < fio_lines() && ask(FIO_LINE_, &(fio_arg_t){ .i = i, .p = l });
}

//--- What an engine finds while a call is at work ---------------------------------------------------------

int fio_key(void) { return keys_given++ ? (keys_given = 1, K_BACK) : K_EXE; }

void fio_said(char const *l1, char const *l2, char const *l3)
{
    if(fio_err[0][0]) return;           /* (the first thing said is the reason) */
    char const *const l[3] = { l1, l2, l3 };
    for(int i = 0; i < 3; i++) fio_casio(l[i] ? l[i] : "", fio_err[i], sizeof fio_err[i]);
}

/* the bytes of the character at s */
static int char_bytes(char const *s) { uint8_t const c = (uint8_t)*s; return (c == 0xe5 || c == 0xe6 || c == 0xe7 || c == 0x7f) && s[1] ? 2 : 1; }
void fio_casio(char const *t, char *out, int size)
{
    int n = 0;
    while(t[n] && n + char_bytes(t + n) < size) n += char_bytes(t + n);
    memmove(out, t, n);
    out[n] = 0;
}

int fio_pick(char const *text, int n, char const *(*word)(int k))
{
    char *end;
    if(text[0] == '#') {
        long k = strtol(text + 1, &end, 10);
        if(end > text + 1 && !*end && k >= 0 && k < n) return (int)k;
    }
    else for(int k = 0; k < n; k++) if(!strcmp(text, word(k))) return k;
    fio_said("That is not a choice", NULL, NULL);
    return -1;
}

//--- A value's text as an expression: m2_to_ascii the other way round ---------------------------------------

static bool parse(char const **s, cursor_t *c, int deep, bool slot);
/* what is in brackets, without them: *s is after the first, and then after the last. slot: a function's, that ends at a comma too */
static bool inside(char const **s, cursor_t *c, int deep, char end, bool slot)
{
    if(!parse(s, c, deep + 1, slot) || **s != end) return false;
    ++*s;
    return true;
}
/* one thing to raise to, or to divide by: a bracket, a number, a letter, a function */
static bool operand(char const **s, cursor_t *c, int deep);
static bool one_fraction(expr_t const *e) { return e->n == 1 && e->it[0].kind == IT_FRAC; }

typedef struct { char const *w; uint8_t kind, slots; uint16_t code; } word_t;
static word_t const word[] = {          /* (one that starts another comes after it) */
    { "asin(", IT_CHAR, 0, TOK_ASIN }, { "acos(", IT_CHAR, 0, TOK_ACOS }, { "atan(", IT_CHAR, 0, TOK_ATAN },
    { "sin(", IT_CHAR, 0, TOK_SIN }, { "cos(", IT_CHAR, 0, TOK_COS }, { "tan(", IT_CHAR, 0, TOK_TAN },
    { "log(", IT_CHAR, 0, TOK_LOG }, { "ln(", IT_CHAR, 0, TOK_LN },
    { "sqrt(", IT_SQRT, 1, 0 }, { "root(", IT_NROOT, 2, 0 }, { "logb(", IT_LOGB, 2, 0 }, { "abs(", IT_ABS, 1, 0 },
    { "integ(", IT_INTEG, 3, 0 }, { "deriv(", IT_DERIV, 2, 0 }, { "sigma(", IT_SUM, 4, 0 },
    { "Ans", IT_CHAR, 0, TOK_ANS }, { "theta", IT_CHAR, 0, 0xE647 }, { "pi", IT_CHAR, 0, 0xE64F },
};
static bool letters(char const **s, cursor_t *c, int deep)
{
    for(unsigned k = 0; k < sizeof word / sizeof *word; k++) {
        int const n = (int)strlen(word[k].w);
        if(strncmp(*s, word[k].w, n)) continue;
        *s += n;
        if(word[k].kind == IT_CHAR) {
            m2_insert_char(c, word[k].code);
            if(word[k].w[n - 1] != '(') return true;
            if(!inside(s, c, deep, ')', false)) return false;
            m2_insert_char(c, ')');
            return true;
        }
        m2_insert_template(c, word[k].kind);
        for(int i = 0; i < word[k].slots; i++) {
            if(!inside(s, c, deep, i == word[k].slots - 1 ? ')' : ',', true)) return false;
            m2_right(c);
        }
        return true;
    }
    static char const *const not_typed[] = { "sec(", "cosec(", "cot(", "sinh(", "cosh(", "tanh(", "exp(", "max(", "min(" };
    for(unsigned k = 0; k < sizeof not_typed / sizeof *not_typed; k++) if(!strncmp(*s, not_typed[k], strlen(not_typed[k]))) return false;     /* (never a product of letters) */
    char const l = *(*s)++;
    m2_insert_char(c, l == 'x' ? 0x90 : l == 'e' ? 'e' : l == 'i' ? 0x7F50 : (uint16_t)toupper((unsigned char)l));
    return true;
}
static void digits(char const **s, cursor_t *c)
{
    while(isdigit((unsigned char)**s) || **s == '.') m2_insert_char(c, (uint8_t)*(*s)++);
    char const *e = *s;
    if(*e != 'E' || !isdigit((unsigned char)e[strchr("+-~", e[1]) && e[1] ? 2 : 1])) return;
    m2_insert_string(c, "\xe6\xf4\xe6\xf5");         /* x10 and its box, as the key types it */
    m2_insert_template(c, IT_POW);
    if(!isdigit((unsigned char)*++e) && *e++ != '+') m2_insert_char(c, 0x87);
    while(isdigit((unsigned char)*e)) m2_insert_char(c, (uint8_t)*e++);
    m2_right(c);
    *s = e;
}
static bool operand(char const **s, cursor_t *c, int deep)
{
    if(**s == '(') { ++*s; return inside(s, c, deep, ')', false); }
    if(**s == '-' || **s == '~') { m2_insert_char(c, **s == '-' ? '-' : 0x87); ++*s; }
    if(isdigit((unsigned char)**s) || **s == '.') { digits(s, c); return true; }
    return isalpha((unsigned char)**s) && letters(s, c, deep);
}
/* a fraction's top typed in brackets needs none */
static void strip(expr_t *e)
{
    int d = 0;
    if(e->n < 3 || e->it[0].kind != IT_CHAR || e->it[0].code != '(') return;
    for(int i = 0; i < e->n; i++) {
        if(e->it[i].kind != IT_CHAR) continue;
        d += m2_opens(e->it[i].code) ? 1 : e->it[i].code == ')' ? -1 : 0;
        if(!d && i < e->n - 1) return;
    }
    if(d) return;
    m2_delete_range(e, e->n - 1, e->n);
    m2_delete_range(e, 0, 1);
}
/* up to a bracket (or in a slot a comma) that isn't its own, or the end */
static bool parse(char const **s, cursor_t *c, int deep, bool slot)
{
    static struct { char const *a; uint16_t code; } const sign[] = {
        { "<=", 0x10 }, { ">=", 0x12 }, { "<>", 0x11 }, { "*", 0xA9 }, { "~", 0x87 }, { "+", '+' }, { "-", '-' }, { "=", '=' }, { "<", '<' }, { ">", '>' }, { ":", ':' }, { "!", '!' } };
    if(deep > 12) return false;
    while(**s && **s != ')') {
        char const ch = **s;
        if(ch == ',' && slot) return true;
        if(ch == ' ') { ++*s; continue; }
        if((uint8_t)ch >= 0x7f) {               /* (Casio's own codes are taken as they are) */
            int const n = char_bytes(*s);
            m2_insert_char(c, n == 2 ? (uint16_t)((uint8_t)ch << 8 | (uint8_t)(*s)[1]) : (uint8_t)ch);
            *s += n;
        }
        else if(ch == ',') { m2_insert_char(c, ','); ++*s; }
        else if(ch == '(') {
            expr_t *e = m2_new(NULL, 0, false);
            if(!e) return false;
            cursor_t in = { e, 0 };
            ++*s;
            bool const ok = inside(s, &in, deep, ')', false), bare = ok && one_fraction(e) && **s != '^';
            if(ok && !bare) m2_insert_char(c, '(');
            if(ok) m2_insert_expr(c, e);
            if(ok && !bare) m2_insert_char(c, ')');
            m2_free(e);
            if(!ok) return false;
        }
        else if(ch == '/') {
            expr_t *const line = c->e;
            m2_insert_capture(c, IT_FRAC);
            if(c->e == line) return false;
            item_t const *it = &c->e->parent->it[c->e->parent_item];
            if(m2_empty(it->a)) return false;
            strip(it->a);
            ++*s;
            if(!operand(s, c, deep)) return false;
            m2_right(c);
        }
        else if(ch == '^') {
            if(!c->pos) return false;
            m2_insert_template(c, IT_POW);
            ++*s;
            if(!operand(s, c, deep)) return false;
            m2_right(c);
        }
        else if(isdigit((unsigned char)ch) || ch == '.') digits(s, c);
        else if(isalpha((unsigned char)ch)) { if(!letters(s, c, deep)) return false; }
        else {
            unsigned k = 0;
            while(k < sizeof sign / sizeof *sign && strncmp(*s, sign[k].a, strlen(sign[k].a))) k++;
            if(k == sizeof sign / sizeof *sign) return false;
            m2_insert_char(c, sign[k].code);
            *s += strlen(sign[k].a);
        }
    }
    return true;
}
expr_t *fio_expr(char const *text)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return NULL;
    cursor_t c = { e, 0 };
    if(parse(&text, &c, 0, false) && !*text) return e;
    m2_free(e);
    return NULL;
}
bool fio_type(char const *text)
{
    fio_type_end();
    fio_text = text;
    fio_typed = fio_expr(text);
    keys_given = 0;
    if(!fio_typed) fio_said(ev_message(EV_SYNTAX), NULL, NULL);
    return fio_typed != NULL;
}
void fio_type_end(void)
{
    m2_free(fio_typed);
    fio_typed = NULL;
    fio_text = NULL;
}

bool fio_fill_usual(uint32_t seed) { (void)seed; return false; }
