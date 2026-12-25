/* V210CAS: the CAS app: a worksheet. What was typed stands left, the answer right, both in Casio's 2D maths, as Calculate's history; the
   maths is cw_run.c's. A part (CGCAS.CGP): opened from HOME (System > CG100+ > CAS on HOME) or HOME's search, kept in CG100P.VAR. */
#include "cw.h"
#include "os.h"
#include "theme.h"
#include "osfont.h"
#include "working.h"
#include "settings.h"
#include "vars.h"
#include "cas.h"
#include "catalog.h"
#include "matrix_ui.h"
#include "homesearch.h"
#include "giac_run.h"
#include "parts.h"
#include "casapp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bopti_image_t img_calc_status;
void working_view(expr_t const *q, expr_t *const *work, int nwork);       /* calc.c */
bool keypad_type(cursor_t *c, int k);

enum { TOP = 24, GAP = 3, NOTE_H = 19, HINT_H = 42, MAXH = 40, ROWS = 48, FIRST_ROW = 23 };
enum { MOD_NONE, MOD_SHIFT, MOD_ALPHA, MOD_ALOCK, MOD_ALOCK_SHIFT };        /* calc.c's */
#define RIGHT at_right(377)
static int hint_h;
#define BOTTOM (FR_H - 1 - hint_h)

/* a line cut into rows, as wide as the page: worked out once */
typedef struct { int16_t n, h, room; int16_t at[ROWS + 1], w[ROWS]; uint8_t up[ROWS], down[ROWS]; } rows_t;
typedef struct {
    expr_t *q, *res, *dec;      /* typed; the answer; the same in decimals (NULL: no other) */
    rows_t *rq, *rr, *rd;
    char *val;                  /* the answer to go on with, in giac's syntax; NULL: a word, or too long */
    expr_t **work;
    int16_t nwork;              /* -1: not asked yet */
    int16_t slide;              /* LEFT / RIGHT on an answer with nowhere to break */
    bool as_dec, approx;
    char note[72];
} ent_t;
static ent_t *hist;
static int nhist, sel = -1, scroll;
static expr_t *line;
static cursor_t cur;
static bool no_cursor;

/*--- rows --------------------------------------------------------------------------------------------------------------------------------------------*/
static expr_t part_of(expr_t const *e, int a, int b) { expr_t p = *e; p.it = e->it + a; p.n = b - a; return p; }
static bool opens(item_t const *t) { return t->kind == IT_CHAR && (t->code == '[' || t->code == '{' || m2_opens(t->code)); }
static bool closes(item_t const *t) { return t->kind == IT_CHAR && (t->code == ')' || t->code == ']' || t->code == '}'); }
static bool digit(item_t const *t) { return t->kind == IT_CHAR && t->code >= '0' && t->code <= '9'; }
/* may a row start at item i? */
static bool may_start(expr_t const *e, int i, bool digits)
{
    item_t const *t = &e->it[i], *p = t - 1;
    if(digits) return digit(t) && digit(p);
    if(p->kind == IT_CHAR && (p->code == ',' || (p->code == ' ' && t->kind == IT_CHAR && t->code != ' '))) return true;
    if(t->kind != IT_CHAR || (t->code != '+' && t->code != '-')) return false;
    if(p->kind != IT_CHAR) return true;
    return !opens(p) && p->code != '=' && p->code != '<' && p->code != '>' && p->code != '+' && p->code != '-' && p->code != 0xA9 && p->code != 0x10 && p->code != 0x12;
}
static void lay_rows(expr_t const *e, rows_t *r)
{
    int room = RIGHT, n = e->n, up, down, w;
    int16_t *iw = part_malloc((size_t)(n + 1) * 2 * sizeof *iw), *deep = iw ? iw + n + 1 : NULL;
    r->room = (int16_t)room;
    r->n = 0;
    if(iw) for(int i = 0, d = 0; i < n; i++) {
        expr_t p = part_of(e, i, i + 1);
        m2_measure(&p, &w, &up, &down);
        iw[i] = (int16_t)w;
        if(closes(&e->it[i])) d--;
        deep[i] = (int16_t)d;
        if(opens(&e->it[i])) d++;
    }
    m2_measure(e, &w, &up, &down);
    int at = 0;
    while(at < n && r->n < ROWS) {
        int end = n;
        if(iw && w > room && r->n < ROWS - 1) {
            int sum = 0, best = 0, first = 0, level = 99;
            for(int i = at; i < n; i++) {
                if(i > at && may_start(e, i, false) && deep[i] < 4) {
                    if(!first) first = i;
                    /* the least nested place that fits; of those the last. One that would leave most of the row empty isn't worth it */
                    if(sum <= room && (deep[i] <= level || sum > room * 2 / 3)) { if(deep[i] <= level || !best) level = deep[i], best = i; }
                }
                sum += iw[i];
                if(sum > room && first) break;
            }
            if(sum > room || best) {
                int left = 0;
                for(int i = at; i < n; i++) left += iw[i];
                if(left <= room) best = 0, first = 0;
                else if(!best) {                    /* one long number? */
                    sum = 0;
                    for(int i = at; i < n && sum + iw[i] <= room; i++) { if(i > at && may_start(e, i, true)) best = i; sum += iw[i]; }
                }
                end = best ? best : first ? first : n;
            }
        }
        expr_t p = part_of(e, at, end);
        int pw;
        m2_measure(&p, &pw, &up, &down);
        r->at[r->n] = (int16_t)at;
        r->w[r->n] = (int16_t)pw;
        r->up[r->n] = (uint8_t)(up > 250 ? 250 : up);
        r->down[r->n++] = (uint8_t)(down > 250 ? 250 : down);
        at = end;
    }
    r->at[r->n] = (int16_t)n;
    r->h = 0;
    for(int i = 0; i < r->n; i++) r->h = (int16_t)(r->h + r->up[i] + r->down[i] + GAP);
    free(iw);
}
static rows_t *rows_of(expr_t const *e, rows_t **r)
{
    if(!*r) { if(!(*r = part_malloc(sizeof **r))) return NULL; (*r)->room = -1; }
    if((*r)->room != RIGHT) lay_rows(e, *r);
    return *r;
}
static expr_t *shown_res(ent_t *h, rows_t ***r) { bool d = h->as_dec && h->dec; if(r) *r = d ? &h->rd : &h->rr; return d ? h->dec : h->res; }
static rows_t *part_rows(ent_t *h, int answer, expr_t **e)
{
    rows_t **r = &h->rq;
    *e = answer ? shown_res(h, &r) : h->q;
    return rows_of(*e, r);
}
static bool noted(ent_t const *h) { return h->note[0] != 0; }
/* where selectable k (2 * entry + answer; 2 * nhist: the line typed) stands */
static void span(int k, int *top, int *h)
{
    int y = 0;
    expr_t *e;
    for(int i = 0; i < nhist; i++) for(int j = 0; j < 2; j++) {
        rows_t *r = part_rows(&hist[i], j, &e);
        int d = r ? r->h : 24;
        if(k == 2 * i + j) { *top = y; *h = d; return; }
        y += d + (j && noted(&hist[i]) ? NOTE_H : 0);
    }
    int w, up, down;
    m2_measure(line, &w, &up, &down);
    *top = y;
    *h = up + down + GAP;
}

/*--- the help under the line: the command the cursor is in --------------------------------------------------------------------------------------------*/
static cw_cmd_t const *hint_cmd;
static char const *hint_t1, *hint_t2;
static int hint_arg;
static bool letter_item(item_t const *t) { return t->kind == IT_CHAR && ((t->code >= 'a' && t->code <= 'z') || (t->code >= 'A' && t->code <= 'Z') || t->code == 0x90 || t->code == 0x7F50 || t->code == '_' || (t->code >= '0' && t->code <= '9')); }
static void hint_find(void)
{
    hint_cmd = NULL;
    hint_t1 = NULL;
    hint_h = 0;
    if(sel >= 0) return;
    expr_t const *e = cur.e;
    int at = cur.pos;
    while(e && !hint_cmd && !hint_t1) {
        int d = 0, arg = 0;
        for(int i = at - 1; i >= 0; i--) {
            item_t const *t = &e->it[i];
            if(closes(t)) d++;
            else if(!opens(t)) { if(t->kind == IT_CHAR && t->code == ',' && !d) arg++; }
            else if(d) d--;
            else {
                if(t->code == '(') {
                    char w[34];
                    int n = 0, j = i;
                    while(j > 0 && n < 32 && letter_item(&e->it[j - 1])) { j--; n++; }
                    for(int k = 0; k < n; k++) { uint16_t c = e->it[j + k].code; w[k] = (char)(c == 0x90 ? 'x' : c == 0x7F50 ? 'i' : c); }
                    for(int k = 0; k < n - 1 && !hint_cmd; k++) { char const *kn = cw_known(w + k, n - k, false); if(kn) hint_cmd = cw_cmd(kn); }
                    hint_arg = arg;
                    if(hint_cmd) break;
                }
                arg = 0;                    /* a bracket or a list of its own: what is round it */
            }
        }
        if(hint_cmd || !e->parent) break;
        item_t const *in = &e->parent->it[e->parent_item];
        if(in->kind == IT_INTEG) { hint_t1 = "Limits left empty: the integral itself"; hint_t2 = "Another letter than x: integrate(sum,letter)"; }
        if(in->kind == IT_DERIV) { hint_t1 = "x=x: the derivative. A number there: its value"; hint_t2 = "Another letter than x: diff(sum,letter)"; }
        at = e->parent_item;
        e = e->parent;
    }
    if(hint_cmd || hint_t1) hint_h = HINT_H;
}
static int fits_in(char const *t, int w) { return os_text_width(OSF_MENU, t) <= w ? OSF_MENU : OSF_NARROW; }
static void hint_box(int y0)
{
    drect(FR_X, y0, FR_X + FR_W - 1, y0 + HINT_H - 1, OS_WHITE);
    for(int x = 0; x < FR_W; x += 2) gint_vram[DWIDTH * y0 + FR_X + x] = OS_BLACK;
}
/* name(arguments), argument arg blue; under it the example */
static void hint_two(cw_cmd_t const *c, int arg, int y0)
{
    char t[100], u[100];
    hint_box(y0);
    snprintf(t, sizeof t, "%s%s", c->name, c->what);
    int f = fits_in(t, FR_W - 8), x = FR_X + 4;
    char *a = strchr(t, '('), *end = strchr(t, ')'), *b = a ? a + 1 : NULL;
    for(int i = 0; b && i < arg; i++) { char *q = strchr(b, ','); if(!q || (end && q > end)) { b = NULL; break; } b = q + 1; }
    if(b && arg >= 0) {
        char *q = strchr(b, ',');
        if(!q || (end && q > end)) q = end ? end : b + strlen(b);
        char k = *b;
        *b = 0; x = os_text(x, y0 + 3, f, OS_BLACK, t); *b = k;
        k = *q;
        *q = 0; x = os_text(x, y0 + 3, f, 0x001f, b); *q = k;
        os_text(x, y0 + 3, f, OS_BLACK, q);
    }
    else os_text(x, y0 + 3, f, OS_BLACK, t);
    snprintf(u, sizeof u, "Example: %s", c->eg);
    os_text(FR_X + 4, y0 + 22, fits_in(u, FR_W - 8), OS_BLACK, u);
}
static void hint_draw(void)
{
    int y0 = FR_Y + BOTTOM + 1;
    if(hint_cmd) { hint_two(hint_cmd, hint_arg, y0); return; }
    hint_box(y0);
    os_text(FR_X + 4, y0 + 3, fits_in(hint_t1, FR_W - 8), OS_BLACK, hint_t1);
    os_text(FR_X + 4, y0 + 22, fits_in(hint_t2, FR_W - 8), OS_BLACK, hint_t2);
}

/*--- the page ----------------------------------------------------------------------------------------------------------------------------------------*/
static int total(void) { int t, h; span(2 * nhist, &t, &h); return t + h; }
#define VIEW (BOTTOM - TOP + 1)
static void keep_visible(void)
{
    int t, h, all = total();
    span(sel >= 0 ? sel : 2 * nhist, &t, &h);
    if(sel >= 0 && (sel & 1) && noted(&hist[sel / 2])) h += NOTE_H;
    if(h > VIEW) {                                  /* taller than the page: any piece of it */
        if(scroll < t) scroll = t;
        if(scroll > t + h - VIEW) scroll = t + h - VIEW;
    }
    else {
        if(scroll > t) scroll = t;
        if(scroll < t + h - VIEW) scroll = t + h - VIEW;
    }
    if(scroll > all - VIEW) scroll = all - VIEW;
    if(scroll < 0) scroll = 0;
}
/* UP and DOWN through a tall one first */
static bool tall_step(int dir)
{
    int t, h, was = scroll;
    span(sel, &t, &h);
    if((sel & 1) && noted(&hist[sel / 2])) h += NOTE_H;
    if(h <= VIEW) return false;
    scroll += 30 * dir;
    if(scroll < t) scroll = t;
    if(scroll > t + h - VIEW) scroll = t + h - VIEW;
    return scroll != was;
}
static void bar(int H)
{
    int y0 = TOP, y1 = BOTTOM - 2, track = y1 - y0 + 1, x = FR_X + LIST_SB_X;
    if(H > VIEW) {
        int len = track * VIEW / H, top;
        if(len < 6) len = 6;
        top = y0 + scroll * track / H;
        if(top + len - 1 > y1) top = y1 - len + 1;
        y0 = top; y1 = top + len - 1;
    }
    drect(x, FR_Y + y0, x, FR_Y + y1, OS_BLACK);
    drect(x - 1, FR_Y + y0 + 1, x - 1, FR_Y + y1 - 1, OS_BLACK);
    drect(x + 1, FR_Y + y0 + 1, x + 1, FR_Y + y1 - 1, OS_BLACK);
}
static int slide_max(rows_t const *r) { int w = 0; for(int i = 0; i < r->n; i++) if(r->w[i] > w) w = r->w[i]; return w > RIGHT ? (w - RIGHT + 23) / 24 * 24 + 24 : 0; }
static int draw_rows(ent_t *h, int answer, int y, bool lit)
{
    expr_t *e;
    rows_t *r = part_rows(h, answer, &e);
    if(!r) return y + 24;
    if(h->slide > slide_max(r)) h->slide = (int16_t)slide_max(r);
    int widest = 0;
    for(int i = 0; i < r->n; i++) if(r->w[i] > widest) widest = r->w[i];
    for(int i = 0; i < r->n; i++) {
        int hh = r->up[i] + r->down[i] + GAP;
        if(y + hh > FIRST_ROW && y <= BOTTOM) {
            expr_t p = part_of(e, r->at[i], r->at[i + 1]);
            bool wide = r->w[i] > RIGHT;
            int x = wide ? (answer ? -h->slide : 0) : answer ? RIGHT - r->w[i] : 0;
            if(lit) {
                int y0 = y < FIRST_ROW ? FIRST_ROW : y, y1 = y + hh - 1 > BOTTOM ? BOTTOM : y + hh - 1, x0 = widest > RIGHT || !answer ? 0 : RIGHT - widest, x1 = widest > RIGHT ? RIGHT : x0 + widest - 1;
                drect(FR_X + x0, FR_Y + y0, FR_X + x1, FR_Y + y1, OS_BLACK);
                theme_sel_rect(FR_X + x0, FR_Y + y0, FR_X + x1, FR_Y + y1);
            }
            if(wide) m2_clip_x(0, RIGHT);
            if(lit) m2_draw_color(&p, x, y + r->up[i], OS_WHITE);
            else m2_draw(&p, x, y + r->up[i], NULL);
            m2_clip_x(0, FR_W - 1);
            if(wide && x < 0) wv_scroll_mark(3, y + r->up[i], true);
            if(wide && x + r->w[i] > RIGHT) wv_scroll_mark(at_right(361), y + r->up[i], false);
        }
        y += hh;
    }
    return y;
}
static void page(void)
{
    os_clear();
    hint_find();
    keep_visible();
    os_status(&img_calc_status);
    keypad_mod_icon(FR_X + 16, FR_Y);
    m2_clip(FIRST_ROW, BOTTOM);
    int y = TOP - scroll;
    for(int i = 0; i < nhist; i++) {
        y = draw_rows(&hist[i], 0, y, sel == 2 * i);
        y = draw_rows(&hist[i], 1, y, sel == 2 * i + 1);
        if(noted(&hist[i])) {
            if(y > 0 && y <= BOTTOM && page_row(y, NOTE_H - 2, FIRST_ROW, BOTTOM)) { int f = fits_in(hist[i].note, RIGHT); os_text(FR_X + RIGHT - os_text_width(f, hist[i].note), FR_Y + y, f, OS_BLACK, hist[i].note); }
            page_row_end();
            y += NOTE_H;
        }
    }
    int w, up, down;
    m2_measure(line, &w, &up, &down);
    if(y <= BOTTOM) field_line(line, sel < 0 && !no_cursor ? &cur : NULL, 0, RIGHT, y + up, FIRST_ROW, BOTTOM);
    m2_clip(0, FR_H - 1);
    if(!nhist && m2_empty(line)) {
        static char const *const t[][2] = { { "CATALOG", "sums by task: solve, factorise ..." }, { "SHIFT CATALOG", "every command, with an example" },
            { "VARIABLE", "what you defined: a:=3, f(x):=2x+1" }, { "TOOLS", "graph, working, copy" }, { "FORMAT", "exact or decimal" } };
        for(int i = 0; i < 5; i++) {
            os_text(FR_X + 8, FR_Y + 84 + 24 * i, OSF_MENU, 0x001f, t[i][0]);
            os_text(FR_X + 138, FR_Y + 84 + 24 * i, fits_in(t[i][1], FR_W - 144), OS_BLACK, t[i][1]);
        }
    }
    bar(total());
    if(hint_h) hint_draw();
}
static void behind(void) { no_cursor = true; page(); no_cursor = false; }

/*--- messages ----------------------------------------------------------------------------------------------------------------------------------------*/
/* title, and a sentence on one or two rows */
static void say(char const *title, char const *why)
{
    char a[80], b[80] = "";
    snprintf(a, sizeof a, "%s", why ? why : "");
    if(os_text_width(OSF_MENU, a) > 290) {
        char *cut = NULL;
        for(char *p = a; (p = strchr(p, ' ')); p++) { *p = 0; bool ok = os_text_width(OSF_MENU, a) <= 290; *p = ' '; if(!ok) break; cut = p; }
        if(cut) { *cut = 0; snprintf(b, sizeof b, "%s", cut + 1); }
    }
    if(b[0]) popup_message3(title, a, b, behind);
    else popup_message(title, a[0] ? a : NULL, behind);
}
static void no_giac(void)
{
    char const *l2 = "The Installer adds it: tick giac";
    if(giac_state() != PART_MISSING && giac_state() != PART_OK) l2 = part_why(giac_state());
    popup_message3("This needs CGGIAC.CGP", l2, "Without it: what Calculate can do", behind);
}

/*--- the entries -------------------------------------------------------------------------------------------------------------------------------------*/
static void work_free(ent_t *h) { for(int i = 0; i < h->nwork; i++) m2_free(h->work[i]); free(h->work); h->work = NULL; h->nwork = -1; }
static void ent_free(ent_t *h)
{
    if(h->q) m2_free(h->q);
    if(h->res) m2_free(h->res);
    if(h->dec) m2_free(h->dec);
    free(h->rq); free(h->rr); free(h->rd); free(h->val);
    work_free(h);
}
static void ent_drop(int i) { ent_free(&hist[i]); memmove(hist + i, hist + i + 1, (size_t)(nhist - i - 1) * sizeof *hist); nhist--; }
static void line_empty(void) { m2_clear(line); cur.e = line; cur.pos = 0; }
static void line_is(expr_t const *e, bool end) { line_empty(); m2_insert_expr(&cur, e); cur.e = line; cur.pos = end ? line->n : 0; sel = -1; }
/* what an answer is when something is done with it: 3 for x=3, the list for more */
static wx value_of(ent_t const *h)
{
    wx v = h->val ? w_read(h->val) : 0;
    if(v && wn[v].op == W_LIST && w_count(v) == 1 && wn[wn[v].kid].op != W_LIST) v = w_copy(wn[v].kid);
    return v;
}
static wx ans(void) { for(int i = nhist - 1; i >= 0; i--) if(hist[i].val) return value_of(&hist[i]); return 0; }
static expr_t *copy_of(ent_t *h)                    /* the answer to put in a line; the caller frees it */
{
    cw_reset();
    wx v = value_of(h);
    if(v && h->as_dec && h->dec) { wx d = cw_decimal(v); if(d) v = d; }
    if(!v || cw_full) return m2_copy(shown_res(h, NULL), NULL, 0);
    expr_t *e = m2_new(NULL, 0, false);
    if(e) w_show(v, e);
    return e;
}

static char *giac_text(wx v)                        /* malloc'd, or NULL */
{
    enum { MOST = 8000 };
    char *t = v && wn[v].op != W_WORD ? part_malloc(MOST) : NULL;
    int n = t ? w_giac(v, t, MOST) : -1;
    if(n < 0) { free(t); return NULL; }
    char *u = realloc(t, (size_t)n + 1);
    return u ? u : t;
}
static void run(bool decimal)
{
    cursor_t at = { line, 0 };
    if(m2_empty(line)) {
        if(!nhist) return;
        line_is(hist[nhist - 1].q, true);
    }
    cw_reset();
    m2_as_stored(line);
    cur.e = line; cur.pos = line->n;
    wx a = w_line(line, &at);
    if(!a) {
        if(cw_full) say("Too long", "The line has too many parts");
        else {
            char t[64];
            cur = at;
            snprintf(t, sizeof t, "There is no command %s", w_unknown);
            if(w_unknown[0]) popup_message3("Syntax ERROR", t, "SHIFT CATALOG has them all", behind);
            else popup_message("Syntax ERROR", NULL, behind);
        }
        return;
    }
    static cw_out_t r;
    behind();                                       /* (a part opened meanwhile shows it) */
    work_begin();
    cw_work(a, line, &r);
    int how = work_end();
    cur.e = line; cur.pos = line->n;
    if(how || r.err == CW_STOP) { work_break(how ? how : WORK_BREAK, behind); return; }
    switch(r.err) {
    case CW_OK: break;
    case CW_SYNTAX: say("Syntax ERROR", r.why); return;
    case CW_ABSENT: no_giac(); return;
    case CW_MEMORY: say("Memory ERROR", "Not enough memory for this sum"); return;
    case CW_LONG: say("Too long", "The answer has too many parts"); return;
    case CW_SLOW: say("Stopped after a minute", "Nothing was found in that time"); return;
    default: say("Math ERROR", r.why); return;
    }
    ent_t n = { .nwork = -1, .approx = r.approx };
    memcpy(n.note, r.note, sizeof n.note);
    n.q = m2_copy(line, NULL, 0);
    n.res = m2_new(NULL, 0, false);
    if(n.q && n.res) w_show(r.show, n.res);
    n.val = giac_text(r.val);
    wx d = cw_full ? 0 : cw_decimal(r.show);
    if(d && !w_same(d, r.show) && (n.dec = m2_new(NULL, 0, false))) w_show(d, n.dec);
    if(!n.q || !n.res || !n.res->n) { ent_free(&n); say(n.res ? "Too long" : "Memory ERROR", "The answer can't be shown"); return; }
    n.as_dec = decimal && n.dec;
    if(nhist == MAXH) ent_drop(0);
    hist[nhist++] = n;
    line_empty();
    sel = -1;
}

/*--- kept in CG100P.VAR ------------------------------------------------------------------------------------------------------------------------------*/
enum { VER = 1, KEEP = 12000 };
static void pack_letters(vpack_t *w)
{
    vp_u8(w, cw_ndefs);
    for(int i = 0; i < cw_ndefs; i++) { cw_def_t const *d = &cw_defs[i]; vp_u8(w, d->name); vp_u8(w, d->narg + 1); for(int k = 0; k < 4; k++) vp_u8(w, d->arg[k]); vp_text(w, d->text); }
    for(int i = 0; i < WS_LETTERS; i++) vp_u8(w, cw_assumed[i]);
}
static void pack(void)
{
    vpack_t w;
    int from = nhist;
    /* the newest that fit */
    for(uint32_t all = 0; from > 0; from--) {
        ent_t const *h = &hist[from - 1];
        vp_begin(&w, 0);
        vp_expr(&w, h->q); vp_expr(&w, h->res); vp_expr(&w, h->dec); vp_text(&w, h->val ? h->val : "");
        all += w.n + 80;
        bool bad = w.fail;
        free(w.p);
        if(bad || all > KEEP) break;
    }
    vp_begin(&w, VER);
    pack_letters(&w);
    vp_u8(&w, nhist - from);
    for(int i = from; i < nhist; i++) {
        ent_t const *h = &hist[i];
        vp_u8(&w, h->as_dec | h->approx << 1);
        vp_expr(&w, h->q); vp_expr(&w, h->res); vp_expr(&w, h->dec);
        vp_text(&w, h->val ? h->val : "");
        vp_text(&w, h->note);
    }
    vp_expr(&w, m2_empty(line) ? NULL : line);
    vp_end(&w, VA_APP_CASW);
}
static void load(void)
{
    vread_t r;
    if(!vr_begin(&r, VA_APP_CASW, VER)) return;
    char *t = part_malloc(8100);
    if(!t) return;
    cw_forget_all();
    int n = vr_u8(&r);
    for(int i = 0; i < n && !r.bad; i++) {
        cw_def_t d;
        d.name = (int8_t)vr_u8(&r); d.narg = (int8_t)(vr_u8(&r) - 1);
        for(int k = 0; k < 4; k++) d.arg[k] = (int8_t)vr_u8(&r);
        vr_text(&r, t, 8100);
        bool ok = d.name >= 0 && d.name < WS_LETTERS && d.narg >= -1 && d.narg <= 4;
        for(int k = 0; k < d.narg && k < 4; k++) ok = ok && d.arg[k] >= 0 && d.arg[k] < WS_LETTERS;
        cw_reset();
        wx v = ok && !r.bad ? w_read(t) : 0;
        if(v) cw_define(d.name, d.narg, d.arg, v);
    }
    for(int i = 0; i < WS_LETTERS; i++) { int a = vr_u8(&r); cw_assumed[i] = (uint8_t)(a < AS_COUNT ? a : 0); }
    cw_told = false;
    n = vr_u8(&r);
    for(int i = 0; i < n && !r.bad && nhist < MAXH; i++) {
        ent_t h = { .nwork = -1 };
        int f = vr_u8(&r);
        h.q = vr_expr(&r); h.res = vr_expr(&r); h.dec = vr_expr(&r);
        vr_text(&r, t, 8100);
        if(t[0] && (h.val = part_malloc(strlen(t) + 1))) strcpy(h.val, t);
        vr_text(&r, h.note, sizeof h.note);
        h.approx = f >> 1 & 1;
        h.as_dec = (f & 1) && h.dec;
        if(r.bad || !h.q || !h.res) { ent_free(&h); break; }
        hist[nhist++] = h;
    }
    if(!r.bad) { expr_t *e = vr_expr(&r); if(e) { line_is(e, true); m2_free(e); } }
    free(t);
}

/*--- CATALOG: sums by task, then all commands ----------------------------------------------------------------------------------------------------------*/
static void put_item(char const *t)
{
    sel = -1;
    if(*t != '#') { cw_type(&cur, t); return; }
    switch(t[1]) {
    case 'D': case 'E': case 'I': case 'J': case 'K': case 'S': {
        int kind = t[1] == 'S' ? IT_SUM : t[1] == 'D' || t[1] == 'E' ? IT_DERIV : IT_INTEG;
        m2_insert_template(&cur, kind);
        cursor_t in = cur;
        if(!in.e->parent) return;
        item_t *it = &in.e->parent->it[in.e->parent_item];
        if(kind == IT_DERIV) { it->code = t[1] == 'E' ? 2 : it->code; cursor_t b = { it->b, 0 }; m2_insert_char(&b, 0x90); }
        if(t[1] == 'K') { cursor_t b = { it->b, 0 }, c = { it->c, 0 }; m2_insert_char(&b, '0'); m2_insert_char(&c, 0x7F53); }
        if(kind == IT_SUM) { cursor_t b = { it->b, 0 }, c = { it->c, 0 }, d = { it->d, 0 }; m2_insert_char(&b, 'K'); m2_insert_char(&c, '1'); m2_insert_char(&d, 'N'); }
        cur.e = it->a; cur.pos = 0;
        return; }
    case 'M': mat_ui_template(&cur, behind); return;
    }
}
static bool commands(void);
static void menus(void)
{
    int at = 0;
    while(1) {
        popitem_t it[MN_COUNT + 1];
        for(int i = 0; i < MN_COUNT; i++) it[i] = (popitem_t){ cw_menus[i], NULL, POP_CHEVRON };
        it[MN_COUNT] = (popitem_t){ "All Commands", NULL, POP_CHEVRON };
        int m = popup_list("CAS", it, MN_COUNT + 1, at, behind);
        if(m < 0) return;
        at = m;
        if(m == MN_COUNT) { if(commands()) return; continue; }
        popitem_t in[24];
        int id[24], n = 0;
        for(int i = 0; i < cw_nitems && n < 24; i++) if(cw_items[i].menu == m) { id[n] = i; in[n++] = (popitem_t){ cw_items[i].label, NULL, 0 }; }
        int c = popup_list(cw_menus[m], in, n, 0, behind);
        if(c < 0) { if(popup_exit_key == K_AC || popup_exit_key == K_HOME) return; continue; }
        put_item(cw_items[id[c]].put);
        return;
    }
}

/*--- SHIFT CATALOG: every command, found by its letters -------------------------------------------------------------------------------------------------*/
static uint8_t const letter_keys[26] = { K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE, K_EXP, K_COMMA, K_SIN, K_COS, K_TAN, K_LPAR, K_RPAR, K_7, K_8, K_9, K_4, K_5, K_6, K_MUL,
    K_DIV, K_1, K_2, K_3, K_PLUS, K_MINUS, K_0 };
static char const *find_in(char const *t, char const *q)       /* q in t, capitals or not */
{
    size_t n = strlen(q);
    for(; *t; t++) if(!strncasecmp(t, q, n)) return t;
    return NULL;
}
static bool same_word(char const *t, char const *q)            /* at the start of one of its words */
{
    size_t n = strlen(q);
    for(char const *p = t; *p; p++) if((p == t || p[-1] == ' ' || p[-1] == '(') && !strncasecmp(p, q, n)) return true;
    return false;
}
/* rows: 0 .. cw_nitems - 1 the menus' (found by their words), then the commands, then giac's others */
static int find_rows(char const *q, uint16_t *f)
{
    int n = 0, more = cw_more(NULL, 0);
    if(!*q) { for(int i = 0; i < cw_ncmds + more; i++) f[n++] = (uint16_t)(cw_nitems + i); return n; }
    char const *also = cw_known(q, (int)strlen(q), false);     /* another spelling: factorise */
    for(int pass = 0; pass < 6; pass++) {
        for(int i = 0; i < cw_nitems + cw_ncmds + more; i++) {
            char w[32];
            char const *t = w;
            int s = 9;
            if(i < cw_nitems) { t = cw_items[i].label; s = same_word(t, q) ? 1 : 9; }
            else if(i < cw_nitems + cw_ncmds) {
                cw_cmd_t const *c = &cw_cmds[i - cw_nitems];
                s = !strcasecmp(c->name, q) || (also && !strcmp(also, c->name)) ? 0 : !strncasecmp(c->name, q, strlen(q)) ? 1 : same_word(c->what, q) ? 3 : find_in(c->name, q) ? 3 : 9;
            }
            else { cw_more(w, i - cw_nitems - cw_ncmds); s = !strncasecmp(w, q, strlen(q)) ? 2 : find_in(w, q) ? 4 : 9; }
            if(s == pass) f[n++] = (uint16_t)i;
        }
    }
    return n;
}
enum { LIST_Y = 48 };
static void draw_find(char const *q, uint16_t const *f, int n, int at, int top, int fit)
{
    char t[80], w[32];
    os_clear();
    os_status(&img_calc_status);
    snprintf(t, sizeof t, "Search: %s", q);
    if(!*q) snprintf(t, sizeof t, "Search: type a name or a word");
    os_text(FR_X + 8, FR_Y + 27, OSF_MENU, 0x001f, t);
    for(int x = 0; x < FR_W; x += 2) gint_vram[DWIDTH * (FR_Y + LIST_Y - 2) + FR_X + x] = OS_BLACK;
    if(!n) os_text(FR_X + 18, FR_Y + LIST_Y + 4, OSF_MENU, OS_BLACK, "No Match");
    bool sb = n > fit;
    for(int k = 0; k < fit && top + k < n; k++) {
        int i = f[top + k], y = LIST_Y + 24 * k;
        bool lit = top + k == at;
        if(lit) { drect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23, OS_BLACK); theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23); }
        char const *a = w, *b = "";
        if(i < cw_nitems) { a = cw_items[i].label; b = cw_menus[cw_items[i].menu]; }
        else if(i < cw_nitems + cw_ncmds) { a = cw_cmds[i - cw_nitems].name; b = cw_cmds[i - cw_nitems].what; }
        else { cw_more(w, i - cw_nitems - cw_ncmds); b = "giac's own"; }
        int x = os_text(FR_X + 18, FR_Y + y + 3, OSF_MENU, lit ? OS_WHITE : OS_BLACK, a);
        if(i >= cw_nitems && i < cw_nitems + cw_ncmds) os_text(x, FR_Y + y + 3, x + os_text_width(OSF_MENU, b) < FR_X + FR_W - 8 ? OSF_MENU : OSF_NARROW, lit ? OS_WHITE : OS_BLACK, b);
        else { int bw = os_text_width(OSF_NARROW, b); if(x + bw + 12 < FR_X + FR_W - 10) os_text(FR_X + FR_W - 10 - bw, FR_Y + y + 4, OSF_NARROW, lit ? OS_WHITE : OS_BLACK, b); }
    }
    if(sb) {
        int y0 = LIST_Y, track = 24 * fit, len = track * fit / n, t0 = y0 + track * top / n, x = FR_X + LIST_SB_X;
        if(len < 6) len = 6;
        if(t0 + len > y0 + track) t0 = y0 + track - len;
        drect(x - 1, FR_Y + t0 + 1, x + 1, FR_Y + t0 + len - 2, OS_BLACK);
        drect(x, FR_Y + t0, x, FR_Y + t0 + len - 1, OS_BLACK);
    }
    int y0 = FR_Y + FR_H - HINT_H, i = n ? f[at] : -1;
    if(i >= cw_nitems && i < cw_nitems + cw_ncmds) {
        cw_cmd_t const *c = &cw_cmds[i - cw_nitems];
        hint_box(y0);
        snprintf(t, sizeof t, "%s", c->eg);
        int x = os_text(FR_X + 4, y0 + 3, OSF_MENU, 0x001f, "Example: ");
        os_text(x, y0 + 3, x + os_text_width(OSF_MENU, t) < FR_X + FR_W - 4 ? OSF_MENU : OSF_NARROW, OS_BLACK, t);
        os_text(FR_X + 4, y0 + 22, OSF_MENU, OS_BLACK, "OK: type it      FORMAT: type the example");
    }
    else {
        hint_box(y0);
        os_text(FR_X + 4, y0 + 3, OSF_MENU, OS_BLACK, i < 0 ? "" : i < cw_nitems ? "OK: type it" : "One of giac's own commands: its answer");
        if(i >= cw_nitems) os_text(FR_X + 4, y0 + 22, OSF_MENU, OS_BLACK, "is shown, but not checked by CG100+");
    }
}
static bool commands(void)                                      /* true: something was typed */
{
    uint16_t *f = part_malloc((size_t)(cw_nitems + cw_ncmds + cw_more(NULL, 0)) * sizeof *f);
    char q[24] = "";
    int nq = 0, at = 0, top = 0, n;
    bool put = false;
    if(!f) return false;
    n = find_rows(q, f);
    key_wait_release();
    while(!put) {
        int fit = (FR_H - HINT_H - LIST_Y) / 24;
        if(at < top) top = at;
        if(at >= top + fit) top = at - fit + 1;
        if(top > n - fit) top = n > fit ? n - fit : 0;
        draw_find(q, f, n, at, top, fit);
        dupdate();
        int k = key_wait(), l = -1;
        for(int i = 0; i < 26; i++) if(letter_keys[i] == k) l = i;
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_CATALOG) break;
        if(k == K_UP || k == K_DOWN) at = list_step(k, at, n);
        else if(k == K_PGUP || k == K_PGDOWN) { at = list_page(k, at, top, fit, n); page_on(k, at, n); }
        else if(k == K_DEL && nq) { q[--nq] = 0; n = find_rows(q, f); at = top = 0; }
        else if((k == K_OK || k == K_EXE || k == K_FORMAT) && n) {
            int i = f[at];
            char w[36];
            if(i < cw_nitems) put_item(cw_items[i].put);
            else {
                bool cmd = i < cw_nitems + cw_ncmds;
                if(k == K_FORMAT && !cmd) continue;
                if(cmd) snprintf(w, sizeof w, "%.30s(|)", cw_cmds[i - cw_nitems].name);
                else { cw_more(w, i - cw_nitems - cw_ncmds); strcat(w, "(|)"); }
                sel = -1;
                cw_type(&cur, k == K_FORMAT ? cw_cmds[i - cw_nitems].eg : w);
            }
            put = true;
        }
        else if(l >= 0 && nq < 20) { q[nq++] = (char)('a' + l); q[nq] = 0; n = find_rows(q, f); at = top = 0; }
    }
    free(f);
    key_wait_release();
    return put;
}

/*--- VARIABLE: what is defined --------------------------------------------------------------------------------------------------------------------------*/
static char const *const as_text[AS_COUNT] = { "", "> 0", "< 0", "\x12 0", "whole number" };
static void linear(wx a, char *t, int size)
{
    expr_t *e = m2_new(NULL, 0, false);
    t[0] = 0;
    if(e && a) { w_show(a, e); m2_to_shown(e, t, size); }
    if(e) m2_free(e);
}
static void name_of(int i, char *t, int size)       /* definition i as it is typed: a, f(x) */
{
    cw_def_t const *d = &cw_defs[i];
    wx a = w_sym(d->name);
    if(d->narg >= 0) { char c[2] = { (char)('A' + d->name), 0 }; a = w_call(c, 0); for(int k = 0; k < d->narg; k++) w_add(a, w_sym(d->arg[k])); }
    linear(a, t, size);
}
static void defined(void)
{
    enum { MOST = CW_DEFS + WS_LETTERS + 1, LT = 24, VT = 40 };
    int at = 0;
    while(1) {
        int n = 0, id[MOST];
        for(int i = 0; i < cw_ndefs; i++) id[n++] = i;
        for(int i = 0; i < WS_LETTERS; i++) if(cw_assumed[i]) id[n++] = 100 + i;
        if(!n) { popup_message3("Nothing is defined yet", "Type a:=3 or f(x):=x\xE5\xC2+1", "(: is SHIFT and the comma key)", behind); return; }
        char *t = part_malloc((size_t)n * (LT + VT));
        popitem_t *it = part_malloc((size_t)(n + 1) * sizeof *it);
        if(!t || !it) { free(t); free(it); return; }
        for(int i = 0; i < n; i++) {
            char *a = t + i * (LT + VT), *b = a + LT, v[160];
            cw_reset();
            if(id[i] < 100) {
                name_of(id[i], a, LT);
                linear(w_read(cw_defs[id[i]].text), v, sizeof v);
                if(!v[0]) strcpy(v, "...");
                int k = (int)strlen(v);
                if(k > VT - 5) { k = VT - 5; while(k && (unsigned char)v[k - 1] >= 0x7f) k--; memcpy(v + k, " ...", 5); }
                strcpy(b, v);
            }
            else { linear(w_sym(id[i] - 100), a, LT); strcpy(b, as_text[cw_assumed[id[i] - 100]]); }
            it[i] = (popitem_t){ a, b, POP_RAW };
        }
        it[n] = (popitem_t){ "Forget All", NULL, 0 };
        int c = popup_list("Defined", it, n + 1, at, behind);
        char title[LT];
        title[0] = 0;
        if(c >= 0 && c < n) strcpy(title, it[c].label);
        free(t);
        free(it);
        if(c < 0) return;
        at = c;
        static char const *const ok[2] = { "OK", "Cancel" }, *const what[2] = { "Type It", "Forget It" };
        if(c == n) { if(popup_ask("Forget All?", ok, 2, behind) == 0) { cw_forget_all(); return; } continue; }
        int w = popup_plain(title, what, 2, behind);
        if(w == 0) {
            cw_reset();
            sel = -1;
            if(id[c] >= 100) { expr_t *e = m2_new(NULL, 0, false); if(e) { w_show(w_sym(id[c] - 100), e); m2_insert_expr(&cur, e); m2_free(e); } }
            else {
                cw_def_t const *d = &cw_defs[id[c]];
                expr_t *e = m2_new(NULL, 0, false);
                if(e) { w_show(w_sym(d->name), e); m2_insert_expr(&cur, e); m2_free(e); }
                if(d->narg >= 0) { m2_insert_char(&cur, '('); m2_insert_char(&cur, ')'); m2_left(&cur); }
            }
            return;
        }
        if(w == 1) { cw_forget(id[c] < 100 ? cw_defs[id[c]].name : id[c] - 100); if(at) at--; }
    }
}

/*--- TOOLS ----------------------------------------------------------------------------------------------------------------------------------------------*/
static int entry_at(void) { return sel >= 0 && sel < 2 * nhist ? sel / 2 : nhist - 1; }
/* its Working, asked of CG100+'s own maths the first time */
static bool has_work(ent_t *h)
{
    if(h->nwork >= 0) return h->nwork > 0;
    h->nwork = 0;
    if(!h->val) return false;
    cw_reset();
    wx a = w_line(h->q, NULL);
    work_begin();
    bool ok = a && cw_working(a, w_read(h->val));
    if(work_end()) { h->nwork = -1; if(!ok) return false; }
    if(!ok) return false;
    h->work = cas_work_rows;
    h->nwork = (int16_t)cas_work_nrows;
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    return h->nwork > 0;
}
static bool plottable(wx a)                         /* a rule for y in x that Graph&Table can draw */
{
    if(wn[a].op == W_SYM) return wn[a].sub == WS_X || wn[a].sub == WS_PI || wn[a].sub == WS_E;
    if(wn[a].op == W_CALL) {
        static char const names[] = " sin cos tan asin acos atan ln log10 exp sqrt root abs ";
        char t[24];
        snprintf(t, sizeof t, " %.20s ", w_name(a));
        if(!strstr(names, t)) return false;
    }
    else if(wn[a].op != W_NUM && wn[a].op != W_ADD && wn[a].op != W_MUL && wn[a].op != W_DIV && wn[a].op != W_NEG && wn[a].op != W_POW) return false;
    W_KIDS(k, a) if(!plottable(k)) return false;
    return true;
}
/* what of an entry can be drawn: g[0], and g[1] for the other side of an equation; how many */
static int curves(ent_t *h, bool answer, wx *g)
{
    cw_reset();
    wx a = answer ? value_of(h) : w_line(h->q, NULL);
    if(!answer && a) a = wn[a].op == W_STO ? w_copy(wn[wn[a].kid].next) : cw_filled(a);
    if(!a || cw_full) return 0;
    while(wn[a].op == W_CALL && (w_is(a, "solve") || w_is(a, "nsolve") || w_is(a, "simplify") || w_is(a, "expand") || w_is(a, "factor")) && w_arg(a, 0)) a = w_copy(w_arg(a, 0));
    if(wn[a].op == W_REL) {
        wx l = wn[a].kid, r = wn[l].next;
        if(wn[l].op == W_SYM && wn[l].sub == 'Y' - 'A') { g[0] = r; return plottable(r) ? 1 : 0; }
        if(!plottable(l) || !plottable(r) || (!w_has(l, WS_X) && !w_has(r, WS_X))) return 0;
        if(wn[l].op == W_SYM) return 0;             /* x=2: an answer, no curve */
        g[0] = l; g[1] = r;
        return wn[r].op == W_NUM && !strcmp(w_name(r), "0") ? 1 : 2;       /* (=0: where it crosses the axis) */
    }
    g[0] = a;
    return w_has(a, WS_X) && plottable(a) ? 1 : 0;
}
static int graph_of(ent_t *h, wx *g)
{
    int n = curves(h, sel >= 0 && (sel & 1), g);
    return n ? n : curves(h, !(sel >= 0 && (sel & 1)), g);
}
static bool leave_for_graph(ent_t *h)               /* true: HOME was pressed there */
{
    wx g[2];
    int n = graph_of(h, g), f = 0, put = 0;
    for(int i = 0; i < n; i++) {
        while(f < VARS_FUNCS && !vars_fn_empty(f)) f++;
        expr_t *e = f < VARS_FUNCS ? m2_new(NULL, 0, false) : NULL;
        if(!e) break;
        w_show(g[i], e);
        if(vars_set_fn(f, (vars_fnattr_t){ VF_Y, 0, 0, (uint8_t)"\1\2\4\3\0"[f % 5], 1 }, e, NULL)) put++;
        m2_free(e);
    }
    if(put < n) { say("Graph&Table is full", "Delete a function there first"); if(!put) return false; }
    pack();
    vars_app_hook(NULL);
    cw_leave();
    int r = home_open_app(4);
    cas_app_here(true);
    vars_app_hook(pack);
    key_wait_release();
    return r != HS_BACK;
}
static bool ask(char const *t) { static char const *const ok[2] = { "OK", "Cancel" }; popup_ask_title_y = 49; bool y = popup_ask(t, ok, 2, behind) == 0; popup_ask_title_y = 45; return y; }
static void clear_all(void) { while(nhist) ent_drop(nhist - 1); sel = -1; scroll = 0; }
static bool tools(void)                             /* true: leave the app */
{
    enum { T_WORK, T_GRAPH, T_COPY, T_DEFS, T_LINE, T_ALL };
    static char const *const name[] = { "Show Working", "Draw Graph", "Copy Answer", "What Is Defined", "Delete Line", "Delete All" };
    popitem_t it[6];
    int id[6], n = 0;
    wx g[2];
    ent_t *h = nhist ? &hist[entry_at()] : NULL;
    for(int i = 0; i < 6; i++) {
        if(i != T_DEFS && !h) continue;
        if(i == T_WORK && !has_work(h)) continue;
        if(i == T_GRAPH && !graph_of(h, g)) continue;
        id[n] = i;
        it[n++] = (popitem_t){ name[i], NULL, i == T_DEFS ? POP_CHEVRON : 0 };
    }
    int c = popup_list("Tools", it, n, 0, behind);
    if(c < 0) return false;
    switch(id[c]) {
    case T_WORK: working_view(h->q, h->work, h->nwork); key_wait_release(); break;
    case T_GRAPH: return leave_for_graph(h);
    case T_COPY: { expr_t *e = copy_of(h); if(e) { clip_put(e); m2_free(e); popup_message3("Copied", "SHIFT . (PASTE) types it, here, in Calculate", "or in any other input line", behind); } break; }
    case T_DEFS: defined(); break;
    case T_LINE: if(ask("Delete Line?")) { int i = entry_at(); ent_drop(i); sel = i < nhist && sel >= 0 ? 2 * i : -1; } break;
    case T_ALL: if(ask("Delete All?")) { clear_all(); line_empty(); } break;
    }
    return false;
}

/*--- the app ------------------------------------------------------------------------------------------------------------------------------------------*/
static bool starts_with_ans(int k) { return keypad_mod() == MOD_NONE && (k == K_PLUS || k == K_MUL || k == K_DIV || k == K_POW || k == K_SQUARE || k == K_MINUS); }
static bool shifted(void) { return keypad_mod() == MOD_SHIFT || keypad_mod() == MOD_ALOCK_SHIFT; }
/* one key; true: the app is left */
static bool key(int k)
{
    if(k >= 0 && (k & K_CLIPKEY)) { field_type(&cur, k, behind); return false; }
    int m = keypad_mod();
    bool lit = sel >= 0, answer = lit && (sel & 1);
    ent_t *h = lit ? &hist[sel / 2] : NULL;
    if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&cur, k); return false; }
    if(k == K_CATALOG) { bool all = shifted(); keypad_mod_clear(); if(all) commands(); else menus(); return false; }
    if(k == K_VARIABLE) { keypad_mod_clear(); defined(); return false; }
    if(k == K_SETTINGS) { keypad_mod_clear(); if(m == MOD_NONE || m == MOD_ALOCK) settings_menu(behind); return false; }
    if(k == K_TOOLS) { keypad_mod_clear(); return tools(); }
    if(k == K_FORMAT && m != MOD_ALPHA && m != MOD_ALOCK) {
        keypad_mod_clear();
        h = nhist ? &hist[entry_at()] : NULL;
        if(h && h->dec) { h->as_dec = !h->as_dec; h->slide = 0; }
        else if(h) popup_message(h->approx ? "No exact form was found" : "Its numbers are whole:", h->approx ? "This is a decimal" : "the decimal is the same", behind);
        return false;
    }
    if(lit && k == K_0 && shifted()) {              /* SHIFT 0: Copy, as on a lit line of Calculate */
        keypad_mod_clear();
        expr_t *e = answer ? copy_of(h) : NULL;
        behind();
        clip_offer(e ? e : h->q);
        clip_offer_copy();
        clip_offer_drop();
        if(e) m2_free(e);
        return false;
    }
    if(k == K_UP || k == K_DOWN) {
        keypad_mod_clear();
        if(lit) {
            if(tall_step(k == K_UP ? -1 : 1)) return false;
            if(k == K_UP) { if(sel) sel--; }
            else sel = sel < 2 * nhist - 1 ? sel + 1 : -1;
            if(sel >= 0) hist[sel / 2].slide = 0;
        }
        else if(k == K_UP ? !m2_up(&cur) && nhist : (m2_down(&cur), false)) sel = 2 * nhist - 1;
        return false;
    }
    if(k == K_PGUP || k == K_PGDOWN) {
        if(!nhist || (!lit && k == K_PGDOWN)) return false;
        int t, hh, to = lit ? sel : 2 * nhist, y0;
        span(to, &y0, &hh);
        if(k == K_PGUP) { while(to > 0 && (span(to - 1, &t, &hh), y0 - t < VIEW)) to--; if(to == sel && to > 0) to--; }
        else { while(to < 2 * nhist && (span(to + 1, &t, &hh), t - y0 < VIEW)) to++; if(to == sel) to++; }
        sel = to < 2 * nhist ? to : -1;
        page_on(k, lit ? sel : 2 * nhist, 2 * nhist + 1);
        return false;
    }
    if(lit) {
        if(k == K_OK || k == K_EXE) {               /* it goes in the line, and in the clipboard, as in Calculate */
            expr_t *e = answer ? copy_of(h) : m2_copy(h->q, NULL, 0);
            sel = -1;
            if(e) { m2_insert_expr(&cur, e); clip_put(e); m2_free(e); }
            return false;
        }
        if(k == K_LEFT || k == K_RIGHT) {
            keypad_mod_clear();
            if(!answer) { line_is(h->q, k == K_LEFT); return false; }
            expr_t *e;
            rows_t *r = part_rows(h, 1, &e);
            int most = r ? slide_max(r) : 0, to = h->slide + (k == K_RIGHT ? 24 : -24);
            h->slide = (int16_t)(to < 0 ? 0 : to > most ? most : to);
            return false;
        }
        if(k == K_DEL && m == MOD_NONE) { if(ask("Delete Line?")) { int i = sel / 2; ent_drop(i); sel = i < nhist ? 2 * i : -1; } return false; }
        if(k == K_BACK || k == K_AC) { sel = -1; keypad_mod_clear(); return false; }
        sel = -1;                                   /* anything else is typed in the line */
    }
    if(k == K_EXE || k == K_OK) { bool d = shifted() && k == K_EXE; keypad_mod_clear(); run(d); return false; }
    if(k == K_AC) {
        keypad_mod_clear();
        if(!m2_empty(line)) line_empty();
        else if(nhist && ask("Delete All?")) clear_all();
        return false;
    }
    if(k == K_BACK) {
        keypad_mod_clear();
        if(m2_empty(line)) return true;
        line_empty();
        return false;
    }
    if((k == K_LEFT || k == K_RIGHT) && !cur.e->parent && cur.e->n) {       /* round the line's ends, as Calculate's */
        if(k == K_LEFT && !cur.pos) { cur.pos = cur.e->n; return false; }
        if(k == K_RIGHT && cur.pos == cur.e->n) { cur.pos = 0; return false; }
    }
    if(m2_empty(line) && starts_with_ans(k) && nhist && hist[nhist - 1].val && k != K_MINUS) m2_insert_char(&cur, TOK_ANS);
    field_type(&cur, k, behind);
    return false;
}

bool cas_app_run(void)
{
    LATE(casapp);
    hist = part_malloc(MAXH * sizeof *hist);
    line = m2_new(NULL, 0, false);
    if(!hist || !line || !cw_open()) {
        free(hist);
        if(line) m2_free(line);
        hist = NULL; line = NULL;
        popup_message("Not enough memory", "Close an app's file and try again", catalog_behind);
        return false;
    }
    nhist = scroll = 0;
    sel = -1;
    line_empty();
    w_ans = ans;
    cw_told = false;
    load();
    vars_app_hook(pack);
#ifdef M2_HOST
    {   /* SIM_CASLINES: a file of lines typed and worked out before the first key (tests/castest.py, the pictures) */
        char const *name = getenv("SIM_CASLINES");
        static bool once;
        FILE *f = name && !once ? fopen(name, "r") : NULL;
        static char l[2000];
        once = true;
        while(f && fgets(l, sizeof l, f)) { l[strcspn(l, "\n")] = 0; if(*l == '>') cw_type(&cur, l + 1); else { cw_type(&cur, l); run(false); } }
        if(f) fclose(f);
    }
#endif
    keypad_mod_clear();
    key_wait_release();
    bool home = false;
    while(1) {
        page();
        dupdate();
        os_shift_exe = sel < 0;
        int k = key_wait();
        os_shift_exe = false;
        if(k == K_HOME) { home = true; break; }
        if(key(k)) { home = os_key_last == K_HOME; break; }
    }
    keypad_mod_clear();
    pack();
    vars_app_hook(NULL);
    cw_leave();
    clear_all();
    cw_forget_all();                                /* (they are in the record) */
    cw_close();
    clip_offer_drop();
    m2_free(line);
    free(hist);
    hist = NULL; line = NULL; cur.e = NULL;
    key_wait_release();
    return home;
}
