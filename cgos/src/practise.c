/* V210PRACT: Practise (practise.h): the questions, the judge, the screens. A part: CGPRACT.CGP */
#include "practise.h"
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "eval.h"
#include "eqapp.h"
#include "working.h"
#include "formio.h"
#include "printed.h"
#include "catalog.h"
#include "letters.h"
#include "lang.h"
#include "parts.h"
#include "sci.h"
#include "subject.h"
#include "batlog.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//--- The questions ----------------------------------------------------------------------------------------

/* A form's name, and its ways to ask with | between them, the easy ones first. A way: what is given, with ; between, then what to find:
     m=[900..1500:100]   the field with this letter in the form's equations gets a number (draw.inc has the marks)
     m~1=...             ... in its unit number 1 (the order of its list, from 0)
     X=#1                a choice, shown with its name; X.=#1: not shown (the question is clear without it)
     g                   the value that the field starts with, shown
     <[2..9]>            at the start: drawn, for the {@1...} after it
     ?F  ?F~1            find the field F, in its unit number 1
     ?'Name'             find the answer with this name
     *                   last: it takes a constant that the question doesn't show, or counts animals: 0.5 % away is right too */
typedef struct { char const *name, *ways, *list; } recipe_t;        /* (list: a shorter name for its row, where the name is too long for the big letters) */
#include "practise_sci.inc"
#include "draw.inc"

/* (the core has their names: a form's TOOLS asks them, sci.c, without opening this part) */
#define KEEP(t) PART_KEEP(t) = { t, sizeof t / sizeof *t, sizeof *t, .texts = 1, .text = { offsetof(recipe_t, name) } }
KEEP(pr_chem);
KEEP(pr_bio);
KEEP(pr_phys);
KEEP(pr_gcse);

enum { S_CHEM, S_BIO, S_PHYS, S_GCSE, NSETS };
static struct { recipe_t const *r; int n; sci_subject_t const *s; uint8_t sj; } const sets[NSETS] = {
    { pr_chem, sizeof pr_chem / sizeof *pr_chem, &sci_chem, SJ_CHEM },
    { pr_bio, sizeof pr_bio / sizeof *pr_bio, &sci_bio, SJ_BIO },
    { pr_phys, sizeof pr_phys / sizeof *pr_phys, &sci_phys, SJ_PHYS },
    { pr_gcse, sizeof pr_gcse / sizeof *pr_gcse, &sci_gcse, SJ_GCSE },
};
/* the forms of set s: first to end - 1 */
static void ids_of(int s, int *first, int *end)
{
    *first = sci_first(sets[s].s);
    *end = sci_count();
    for(int k = 0; k < NSETS; k++) { int const f = sci_first(sets[k].s); if(f > *first && f < *end) *end = f; }
}
static int id_of(int s, int r)          /* its form, -1: none has the name */
{
    int a, b;
    ids_of(s, &a, &b);
    for(int i = a; i < b; i++) if(!strcmp(sci_form(i, NULL)->name, sets[s].r[r].name)) return FIO_ID(FIO_SCI, i);
    return -1;
}
static bool recipe_of(int id, int *s, int *r)
{
    int a, b;
    if(FIO_ENGINE(id) != FIO_SCI) return false;
    for(*s = 0; *s < NSETS; ++*s) {
        ids_of(*s, &a, &b);
        if(FIO_N(id) < a || FIO_N(id) >= b) continue;
        char const *name = sci_form(FIO_N(id), NULL)->name;
        for(*r = 0; *r < sets[*s].n; ++*r) if(!strcmp(sets[*s].r[*r].name, name)) return true;
        return false;
    }
    return false;
}
static int ways_of(recipe_t const *r) { int n = 1; for(char const *p = r->ways; *p; p++) n += *p == '|'; return n; }

#define ROWS 6
typedef struct {
    int s, r, way, id;
    uint32_t seed;
    char title[48];
    struct { char name[48], sh[32], unit[32], text[48]; expr_t *e; } row[ROWS];
    int n;
    char find[48], sh[32], unit[32];    /* what is asked */
    expr_t *ans;                        /* the answer as the form writes it */
    char text[96];                      /* ... on one line */
    double v;
    int sf;                             /* the figures it is given to */
    uint8_t kind;                       /* PR_EXACT ... */
} question_t;
static question_t q;
static expr_t *lines[80];               /* its Working */
static uint8_t head[80];
static int nlines;

static void q_free(void)
{
    for(int i = 0; i < ROWS; i++) m2_free(q.row[i].e);
    m2_free(q.ans);
    memset(&q, 0, sizeof q);
}
static void lines_free(void) { while(nlines) m2_free(lines[--nlines]); }

/* the symbol beside a name: not one that is only the name again, or a word (reactant, c(stock)) */
static void symbol(char const *sh, char const *name, char *out)
{
    int run = 0;
    for(char const *p = sh; *p && run < 4; p++) run = islower((unsigned char)*p) ? run + 1 : 0;
    strcpy(out, run == 4 || !strcmp(sh, name) ? "" : sh);
}
static int field_with(char sym, fio_field_t *f) { for(int i = 0; fio_field(i, f); i++) if(f->sym == sym) return i; return -1; }

static int figures_in(char const *t)    /* the significant figures of a number as it is written; a whole one's last zeros don't count */
{
    int n = 0, zeros = 0;
    bool dot = false;
    for(; *t; t++) {
        if((uint8_t)*t == 0xa9 || *t == 'E') break;             /* x10 to something */
        if(*t == '.') dot = true;
        if(!isdigit((unsigned char)*t)) { if(n && *t != '.') break; continue; }
        if(*t == '0' && !n) continue;
        n++;
        zeros = *t == '0' ? zeros + 1 : 0;
    }
    return dot ? n : n - zeros;
}

/* One draw of way w of recipe r into the form that is open. false: this draw can't be asked */
static bool fill(draw_t *d, char const *w, char const *end)
{
    char t[160];
    fio_field_t f;
    d->n = 0;
    if(*w == '<') { char const *e = strchr(w, '>'); if(!fill_text(d, w + 1, e, t, sizeof t)) return false; w = e + 1; }
    for(; *w != '?'; w += *w == ';') {
        char const *e = w + strcspn(w, ";|");
        int const i = field_with(*w++, &f);
        bool show = true;
        if(i < 0 || e > end) return false;
        if(*w == '~') { if(!fio_set_unit(i, w[1] - '0')) return false; w += 2; }
        if(*w == '.') { show = false; w++; }
        if(*w == '=') {
            if(!fill_text(d, w + 1, e, t, sizeof t) || !fio_set(i, t)) return false;
        }
        w = e;
        if(!show) continue;
        if(q.n == ROWS || !fio_field(i, &f)) return false;
        fio_get(i, t, sizeof t);
        strcpy(q.row[q.n].name, f.name);
        symbol(f.sh, f.name, q.row[q.n].sh);
        strcpy(q.row[q.n].unit, f.unit);
        if(f.kind == FIO_CHOICE) fio_casio(t, q.row[q.n].text, sizeof q.row[0].text);
        else if(f.kind == FIO_FORMULA_ && !strchr("0123456789.", t[0])) {       /* a substance where its Mr could be */
            strcpy(q.row[q.n].name, "Formula");
            q.row[q.n].sh[0] = 0;
            sci_pretty(t, q.row[q.n].text, sizeof q.row[0].text);
        }
        else {
            if(!(q.row[q.n].e = fio_expr(t))) return false;
            m2_set_small(q.row[q.n].e);
        }
        q.n++;
    }
    w++;
    if(*w == '\'') {
        int const n = (int)strcspn(++w, "'");
        memcpy(q.find, w, n);
        q.find[n] = 0;
        w += n + 1;
    }
    else {
        int const i = field_with(*w++, &f);
        if(i < 0 || (*w == '~' && !fio_set_unit(i, w[1] - '0'))) return false;
        if(*w == '~') w += 2;
        strcpy(q.find, f.name);
        symbol(f.sh, f.name, q.sh);
    }
    if(!fio_solve()) return false;
    fio_answer_t a;
    for(int i = 0; fio_answer(i, &a); i++) if(!strcmp(a.name, q.find)) {
        char *e;
        if(isnan(a.v)) { a.v = strtod(a.text, &e); if(e == a.text || *e) return false; }       /* (a whole number written as a text) */
        if(!isfinite(a.v) || !a.v || !a.e) return false;
        q.v = a.v;
        q.ans = m2_copy(a.e, NULL, 0);
        m2_set_small(q.ans);
        strcpy(q.unit, a.unit);
        fio_casio(a.text, q.text, sizeof q.text);
        q.sf = figures_in(a.text);
        if(q.sf < 2) q.sf = 2;
        q.kind = (a.unit[0] ? PR_UNIT : 0) | (*w == '*' ? PR_LOOSE : 0) | (!strcmp(a.unit, "K") || !strcmp(a.unit, "\x9c" "C") ? PR_TEMP : 0);
        if(*w != '*' && !a.unit[0] && a.v == round(a.v) && strtod(a.text, NULL) == a.v) q.kind |= PR_EXACT;       /* a number of things, and written in full */
        return true;
    }
    return false;
}

/* The question of recipe r of set s, way, seed: always the same one. working: its lines too (the form has to write them) */
static bool ask(int s, int r, int way, uint32_t seed, bool working)
{
    recipe_t const *const c = &sets[s].r[r];
    int const id = id_of(s, r);
    char const *w = c->ways;
    draw_t d = { .seed = seed + 40503u + 977u * (uint32_t)way };
    bool ok = false;
    for(int k = 0; k < 3; k++) d.seed = (d.seed ^ d.seed >> 15) * 2654435761u;
    for(int k = way; k; k--) w = strchr(w, '|') + 1;
    char const *const end = w + strcspn(w, "|");
    for(int tries = 0; !ok && tries < 12; tries++) {
        q_free();
        if(id < 0 || !fio_open(id, FIO_FRESH)) return false;
        ok = fill(&d, w, end);
        if(!ok) fio_close();
    }
    if(!ok) return false;
    q.s = s; q.r = r; q.way = way; q.id = id; q.seed = seed;
    fio_casio(c->name, q.title, sizeof q.title);
    if(working) {
        fio_line_t l;
        lines_free();
        for(int i = 0; i < 78 && fio_line(i, &l); i++) if(l.e && (lines[nlines] = m2_copy(l.e, NULL, 0)) != NULL) head[nlines++] = l.kind;
    }
    fio_close();
    return true;
}

//--- The judge ----------------------------------------------------------------------------------------------

/* v written to k figures is x (a half may have gone either way) */
static bool rounds_to(double v, double x, int k)
{
    double const u = pow(10, floor(log10(fabs(v)) + 1e-12) + 1 - k), m = x / u;
    return fabs(m - round(m)) < 1e-6 * (1 + fabs(m) * 1e-6) && fabs(x - v) <= 0.5 * u * (1 + 1e-6);
}
static int right_to(double x, double v)             /* the most figures that x is v to: 0 none, 99 it is v */
{
    if(fabs(x - v) <= 1e-9 * fabs(v)) return 99;
    int k = 10;
    while(k && !rounds_to(v, x, k)) k--;
    return k;
}
pr_verdict_t practise_judge(double x, double v, int n, int kind, char *why, int size)
{
    bool const exact = kind & PR_EXACT;
    static struct { double k; char const *t; } const times[] = { { 60, "60" }, { 3600, "3600" }, { 3.6, "3.6" } };
    why[0] = 0;
    if(!isfinite(x)) return PR_NOT_YET;
    int const k = x ? right_to(x, v) : 0;
    if(k == 99 || (!exact && k >= 2) || ((kind & PR_LOOSE) && fabs(x - v) <= 0.005 * fabs(v))) return PR_RIGHT;
    if(exact ? k >= 2 : k == 1 && fabs(x - v) <= 0.05 * fabs(v)) {
        if(exact) snprintf(why, size, "That is rounded: give all of it");
        else snprintf(why, size, "Right to 1 s.f.: give %d", n);
        return PR_NEARLY;
    }
    if(exact && fabs(x - v) < 0.5 && fabs(x - v) <= 0.003 * fabs(v)) { snprintf(why, size, "It is a whole number"); return PR_NEARLY; }
    if(x && right_to(-x, v) >= 2) { snprintf(why, size, "The right size: look at its sign"); return PR_NOT_YET; }
    if((kind & PR_UNIT) && x) {
        for(int p = -12; p <= 12; p++) if(p && right_to(x / pow(10, p), v) >= 2) {
            char t[16] = "1";
            if(abs(p) > 6) snprintf(t, sizeof t, "10^%d", abs(p)); else for(int i = 0; i < abs(p); i++) strcat(t, "0");
            snprintf(why, size, p > 0 ? "%s times too large: check the units" : "%s times too small: check the units", t);
            return PR_NEARLY;
        }
        for(unsigned i = 0; i < sizeof times / sizeof *times; i++) for(int big = 0; big < 2; big++) if(right_to(big ? x / times[i].k : x * times[i].k, v) >= 2) {
            snprintf(why, size, big ? "%s times too large: check the units" : "%s times too small: check the units", times[i].t);
            return PR_NEARLY;
        }
        if((kind & PR_TEMP) && fabs(fabs(x - v) - 273) < 0.6) { snprintf(why, size, "273 away: kelvin or degrees C?"); return PR_NEARLY; }
    }
    if(!exact && fabs(x - v) <= 0.02 * fabs(v)) { snprintf(why, size, "Close, but not close enough"); return PR_NEARLY; }
    return PR_NOT_YET;
}

//--- The question's screen ------------------------------------------------------------------------------------

#define GREY 0x7bef
#define TOP 48
static expr_t *te, *said;               /* the answer that is typed; the last one judged */
static cursor_t tc;

static int put_expr(expr_t const *e, int x, int y, uint16_t c)      /* e with its small line's top at row y; returns where it ends */
{
    int w, up, down;
    m2_measure(e, &w, &up, &down);
    m2_draw_color(e, FR_X + x, FR_Y + y, c);
    return x + w;
}
static int put_name(int x, int y, char const *name, char const *sh)
{
    x = eq_put(x, y, OSF_MENU, OS_BLACK, name);
    if(sh[0]) { x = eq_put(x, y, OSF_MENU, OS_BLACK, ", "); x = eq_put(x, y, OSF_MENU, OS_BLACK, sh); }
    return x;
}
static int asked(int y)                 /* what is given and what to find, from row y; the row after them */
{
    int const step = q.n > 5 ? 16 : q.n > 4 ? 18 : 21;
    for(int i = 0; i < q.n; i++, y += step) {
        int x = put_name(4, y, q.row[i].name, q.row[i].sh);
        x = eq_put(x, y, OSF_MENU, OS_BLACK, q.row[i].e ? " = " : ": ");
        x = q.row[i].e ? put_expr(q.row[i].e, x, y - 4, OS_BLACK) : eq_put(x, y, OSF_MENU, OS_BLACK, q.row[i].text);
        eq_put(x + 5, y, OSF_MENU, OS_BLACK, q.row[i].unit);
    }
    int const x = eq_put(4, y + 2, OSF_MENU, EQ_BLUE, "Find") + 6;
    put_name(x, y + 2, q.find, q.sh);
    return y + step + 2;
}
static void draw_ask(void)
{
    eq_blank();
    eq_title(q.title);
    asked(q.n > 5 ? TOP - 3 : TOP);
    int const y = at_bottom(164), ux = at_right(376) - os_text_width(OSF_MENU, q.unit);
    eq_bar(0, y - 4, FR_W - 1, y - 4, GREY);
    int x = 4;
    if(q.sh[0]) { x = eq_put(x, y + 4, OSF_MENU, OS_BLACK, q.sh); x = eq_put(x, y + 4, OSF_MENU, OS_BLACK, " = "); }
    eq_put(ux, y + 4, OSF_MENU, OS_BLACK, q.unit);
    if(m2_empty(te)) eq_put(x + 16, y + 4, OSF_MENU, GREY, "Your answer");
    int w, up, down;
    m2_measure(te, &w, &up, &down);
    field_line(te, &tc, x, ux - 6, up + down > 24 ? y - 2 + up : y, up + down > 24 ? y - 2 : y - up, FR_H - 1);
}

/* what is typed as a number; false: a message was shown */
static bool typed_value(double *v)
{
    char a[160];
    double lv;
    pn_close(te);
    m2_to_ascii(te, a, sizeof a);
    lt_begin();
    if(lt_value(a, &lv) == LT_LETTER) { eq_error(LT_TITLE, LT_WHY, draw_ask); return false; }
    value_t const keep = ev_ans;
    expr_t *res = m2_new(NULL, 0, false);
    int r = ev_line(a, res);
    m2_free(res);
    *v = ev_ans.d;
    if(r == EV_OK && (ev_ans.im || ev_ans.kind)) r = ev_ans.im ? EV_NONREAL : EV_SYNTAX;
    ev_ans = keep;
    if(r == EV_OK && !isfinite(*v)) r = EV_MATH;
    if(r != EV_OK) { eq_error(ev_message(r), NULL, draw_ask); return false; }
    return true;
}

enum { P_BACK, P_HOME, P_DONE, P_WORKING, P_NEXT };
static int type_answer(double *v)
{
    int rc;
    key_wait_release();
    field_printed = true;
    while(1) {
        draw_ask();
        dupdate();
        int const k = key_wait();
        if(k == K_HOME) { rc = P_HOME; break; }
        if(k == K_BACK) { rc = P_BACK; break; }
        if(k == K_AC) { m2_clear(te); tc = (cursor_t){ te, 0 }; continue; }
        if(k == K_TOOLS) {
            static popitem_t const it[2] = { { "Working", NULL, 0 }, { "Next Question", NULL, 0 } };
            int const r = popup_list("Tools", it, 2, 0, draw_ask);
            if(r < 0) continue;
            rc = r ? P_NEXT : P_WORKING;
            break;
        }
        if(k != K_EXE && k != K_OK) { field_type(&tc, k, draw_ask); continue; }
        if(m2_empty(te) || !typed_value(v)) continue;
        rc = P_DONE;
        break;
    }
    field_printed = false;
    return rc;
}

//--- The verdict, the Working -------------------------------------------------------------------------------------

static pr_verdict_t verdict;
static char why[80];
static char const *choice[3];
static int nchoice, picked;
static void draw_answer(int x, int y)
{
    if(q.sh[0]) { x = eq_put(x, y, OSF_MENU, EQ_BLUE, q.sh); x = eq_put(x, y, OSF_MENU, EQ_BLUE, " = "); }
    x = put_expr(q.ans, x, y - 4, EQ_BLUE);
    eq_put(x + 5, y, OSF_MENU, EQ_BLUE, q.unit);
}
static void draw_verdict(void)
{
    eq_blank();
    eq_title(verdict == PR_RIGHT ? "Right" : verdict == PR_NEARLY ? "Nearly" : "Not Yet");
    int y = TOP + 2;
    if(verdict == PR_RIGHT) { draw_answer(4, y); y += 24; }
    else {
        int x = eq_put(4, y, OSF_MENU, OS_BLACK, "Your answer") + 8, w, up, down;
        if(said) m2_measure(said, &w, &up, &down);
        if(said && up + down <= 24 && x + w < FR_W - 60) { x = put_expr(said, x, y - 4, OS_BLACK); eq_put(x + 5, y, OSF_MENU, OS_BLACK, q.unit); }
        y += 24;
    }
    if(why[0]) eq_put(4, y, OSF_MENU, OS_BLACK, why);
    for(int i = 0; i < nchoice; i++) {
        y = at_bottom(112) + 24 * i;
        if(i == picked) eq_bar(0, y, list_end(false), y + 23, OS_BLACK);
        eq_put(18, y, OSF_MATH, i == picked ? OS_WHITE : OS_BLACK, choice[i]);
    }
}

typedef struct { int8_t what; uint8_t h; wvline_t w; } wrow_t;      /* what: 0 a line, 1 the question's, 2 its answer, 3 a rule */
static wrow_t *wr;
static int nwr, wtop;
static int w_high(int i) { return wr[i].h; }
static void draw_working(void)
{
    eq_blank();
    if(!wtop) eq_title("Working");
    read_page_t const pg = { nwr, TOP, FR_H, w_high, false };
    int const end = read_fits(&pg, wtop), y0 = read_y(&pg, wtop);
    int y = y0;
    for(int i = read_line(&pg, wtop); i < nwr && (i < end || page_row(y, wr[i].h, y0, TO_PAGE)); page_row_end(), y += wr[i++].h) {
        if(wr[i].what == 2) draw_answer(4, y + 2);
        else wv_draw_at(&wr[i].w, 4, y, OS_BLACK, y0, FR_H - 1);
    }
    read_bar(&pg, wtop);
}
static bool working(void)               /* true: HOME */
{
    int const s = q.s, r = q.r, way = q.way;
    uint32_t const seed = q.seed;
    bool home = false;
    bool const lower = m2_lower;
    if(!ask(s, r, way, seed, true)) { eq_error("Memory ERROR", NULL, eq_blank); return false; }
    wr = malloc(240 * sizeof *wr);
    if(!wr) { lines_free(); eq_error("Memory ERROR", NULL, eq_blank); return false; }
    m2_lower = false;                   /* (its letters are written as they are meant) */
    nwr = wtop = 0;
    for(int i = 0; i < nlines; i++) {
        wvline_t L[8];
        int const n = wv_wrap(lines[i], L, 0, 8, FR_W - 20);
        for(int j = 0; j < n && nwr < 238; j++) wr[nwr++] = (wrow_t){ 0, (uint8_t)wv_line_h(&L[j]), L[j] };
    }
    wr[nwr++] = (wrow_t){ .what = 2, .h = 26 };
    key_wait_release();
    while(1) {
        draw_working();
        dupdate();
        int const k = key_wait();
        if(k == K_HOME) home = true;
        if(k == K_HOME || k == K_BACK || k == K_EXE || k == K_OK) break;
        read_page_t const pg = { nwr, TOP, FR_H, w_high, false };
        wtop = read_key(&pg, k, wtop);
    }
    m2_lower = lower;
    free(wr);
    wr = NULL;
    lines_free();
    return home;
}

/* What next, after a verdict or the Working: P_... (P_DONE: try again) */
static int after(void)
{
    nchoice = picked = 0;
    choice[nchoice++] = verdict == PR_RIGHT ? "Next Question" : "Try Again";
    choice[nchoice++] = "Working";
    if(verdict != PR_RIGHT) choice[nchoice++] = "Next Question";
    key_wait_release();
    while(1) {
        draw_verdict();
        dupdate();
        int const k = key_wait();
        if(k == K_HOME) return P_HOME;
        if(k == K_BACK) return verdict == PR_RIGHT ? P_BACK : P_DONE;
        if(k == K_UP || k == K_DOWN) picked = list_step(k, picked, nchoice);
        if(k != K_EXE && k != K_OK) continue;
        if(choice[picked][0] == 'W') { if(working()) return P_HOME; continue; }
        return choice[picked][0] == 'N' ? P_NEXT : P_DONE;
    }
}

/* The question in q until it is over: P_BACK, P_HOME, P_NEXT; *right: at the first or a later try, without the Working before it */
static int one(bool *right)
{
    int rc = P_NEXT;
    double x;
    *right = false;
    te = m2_new(NULL, 0, false);
    if(!te) return P_BACK;
    tc = (cursor_t){ te, 0 };
    while(1) {
        rc = type_answer(&x);
        if(rc == P_WORKING) { if(working()) { rc = P_HOME; break; } continue; }
        if(rc != P_DONE) break;
        m2_free(said);
        said = m2_copy(te, NULL, 0);
        if(said) m2_set_small(said);
        verdict = practise_judge(x, q.v, q.sf, q.kind, why, sizeof why);
        if(verdict == PR_RIGHT) *right = true;
        rc = after();
        if(rc != P_DONE) break;
    }
    m2_free(te);
    m2_free(said);
    te = said = NULL;
    return rc;
}

static uint32_t new_seed(void)
{
    static uint32_t n;
#ifdef M2_HOST
    if(getenv("SIM_PRSEED")) return (uint32_t)atoi(getenv("SIM_PRSEED")) + n++;
#endif
    return os_rtc_s() * 16u + cg_us() + n++;
}

bool practise_has(int id)
{
    LATE(pract);
    int s, r;
    return recipe_of(id, &s, &r);
}

bool practise_form(int id)
{
    LATE(pract);
    int s, r, way = 0, rc = P_NEXT;
    bool right;
    if(!recipe_of(id, &s, &r)) return false;
    int const n = ways_of(&sets[s].r[r]);
    while(rc == P_NEXT) {
        if(!ask(s, r, way, new_seed(), false)) { eq_error("Memory ERROR", NULL, eq_blank); break; }
        rc = one(&right);
        if(right && way < n - 1) way++;
    }
    q_free();
    return rc == P_HOME;
}

//--- All of them ---------------------------------------------------------------------------------------------------

static int list_set;
static uint8_t list_r[128];
static int nlist;
static char const *list_name(int i, bool list)
{
    if(!i) return "Mixed";
    recipe_t const *const c = &sets[list_set].r[list_r[i - 1]];
    return list && c->list ? c->list : c->name;
}
static bool mixed(int s)                /* any form of the subject, harder after each right one */
{
    int level = 0, rc = P_NEXT;
    bool right;
    while(rc == P_NEXT) {
        uint32_t const seed = new_seed();
        int const r = list_r[(seed * 2654435761u >> 8) % (uint32_t)nlist], n = ways_of(&sets[s].r[r]);
        if(!ask(s, r, level < n ? level : n - 1, seed, false)) { eq_error("Memory ERROR", NULL, eq_blank); break; }
        rc = one(&right);
        if(right && level < 2) level++;
    }
    q_free();
    return rc == P_HOME;
}
static bool topics(int s)               /* a subject's forms; true: HOME */
{
    int at = 0, top = 0;
    list_set = s;
    nlist = 0;
    for(int r = 0; r < sets[s].n && nlist < 127; r++) if(id_of(s, r) >= 0) list_r[nlist++] = (uint8_t)r;
    while(1) {
        list_set = s;
        int const i = menu_list(subjects[sets[s].sj].name, list_name, nlist + 1, &at, &top);
        if(i < 0) return popup_exit_key == K_HOME;
        if(i ? practise_form(id_of(s, list_r[i - 1])) : mixed(s)) return true;
    }
}
static uint8_t page_set[NSETS];
static char const *page_name(int i, bool list) { (void)list; return subjects[sets[page_set[i]].sj].name; }
bool practise_page(void)
{
    LATE(pract);
    int at = 0, top = 0;
    while(1) {
        int n = 0;
        for(int s = 0; s < NSETS; s++) if(subject_on(sets[s].sj) && id_of(s, 0) >= 0) page_set[n++] = (uint8_t)s;
        if(!n) { popup_message("Tick a subject first:", "System > CG100+ > My Subjects", eq_blank); return false; }
        int const i = menu_list("Practise", page_name, n, &at, &top);
        if(i < 0) return popup_exit_key == K_HOME;
        if(topics(page_set[i])) return true;
    }
}

#ifdef M2_HOST
/* Every way of every recipe, for tests/v210practest.py and for the list a person reads: tabs between, on stdout */
void practise_dump(int seeds)
{
    char t[200];
    double x, v;
    int n, kind;
    while(!seeds && scanf("%lf %lf %d %d", &x, &v, &n, &kind) == 4) {
        int const r = practise_judge(x, v, n, kind, why, sizeof why);
        printf("%s\t%s\n", r == PR_RIGHT ? "right" : r == PR_NEARLY ? "nearly" : "not yet", why);
    }
    for(int s = 0; s < NSETS; s++) for(int r = 0; r < sets[s].n; r++) for(int w = 0; w < ways_of(&sets[s].r[r]); w++) for(int k = 0; k < seeds; k++) {
        printf("%s\t%s\t%d\t%d\t", sci_first(sets[s].s) >= 0 ? subjects[sets[s].sj].name : "", sets[s].r[r].name, w, k);
        if(!ask(s, r, w, (uint32_t)k, false)) { printf("FAIL\t%d\t%s\t%s", id_of(s, r), fio_err[0], fio_err[1]); if(id_of(s, r) >= 0 && fio_open(id_of(s, r), FIO_FRESH)) { draw_t d = { .seed = 7 }; char const *p = sets[s].r[r].ways; for(int i = w; i; i--) p = strchr(p, '|') + 1; q_free(); fill(&d, p, p + strcspn(p, "|")); printf("\t%s\t%s\tfind %s\tn=%d", fio_err[0], fio_err[1], q.find, q.n); fio_answer_t a; for(int i = 0; fio_answer(i, &a); i++) printf("\t[%s=%s %s]", a.name, a.text, a.unit); fio_close(); } printf("\n"); continue; }
        for(int i = 0; i < q.n; i++) {
            if(q.row[i].e) m2_to_ascii(q.row[i].e, t, sizeof t); else strcpy(t, q.row[i].text);
            printf("%s\v%s\v%s\v%s\f", q.row[i].name, q.row[i].sh, t, q.row[i].unit);
        }
        printf("\t%s\v%s\t%s\t%s\t%.12g\t%d%s%s%s\n", q.find, q.sh, q.text, q.unit, q.v, q.sf, q.kind & PR_EXACT ? "E" : "", q.kind & PR_TEMP ? "T" : "", q.kind & PR_LOOSE ? "L" : "");
    }
    q_free();
}
#endif
