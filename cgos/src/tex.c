/* V210TEX: maths as TeX sets it (tex.h). The rules are those of The TeXbook, appendix G, in whole pixels: what stands beside what has which room (gaps),
   how high a power stands, how far a fraction's parts are from its bar.

   One pass: put() makes a list of things to draw for a run of items, from a pen at 0, 0 on, and says how large it is; whoever asked moves the list to its
   place. Nothing is laid out twice however deep it is. Rows count down; row -1 is the lowest one above the base line. */
#define TX_MAP
#include "tex.h"
#include "readtext.h"
#include "osfont.h"
#include "theme.h"
#include "parts.h"
#include "coldstr.h"
#include <gint/display.h>
#include <stdlib.h>
#include <string.h>
#ifdef M2_HOST
#include <stdio.h>
#endif

//--- Sizes ------------------------------------------------------------------------------------------------------------------------------

enum { E15, E17, E19, E24, E28 };
static uint8_t const em_px[] = { 15, 17, 19, 24, 28 }, em_xh[] = { 7, 7, 8, 10, 12 }, em_axis[] = { 4, 5, 5, 7, 8 };      /* (tools/mktexfont.py's; axis: the row of a fraction's bar) */
/* a page's sizes: a formula on a line of its own, one in a sentence: its letters, its raised ones, what is raised in those */
static uint8_t const sizes[5][2][3] = {
    { { E19, E15, E15 }, { E17, E15, E15 } }, { { E24, E17, E15 }, { E19, E15, E15 } }, { { E28, E19, E15 }, { E24, E17, E15 } },
    { { E19, E15, E15 }, { E19, E15, E15 } },
    { { E28, E19, E17 }, { E19, E17, E17 } } };             /* V210TEXIN: a line that is typed: figures as high as Casio's, powers no lower than its */
static uint8_t const *now;                  /* one of these */
enum { SD, ST, SS, SSS };                   /* the styles: on its own line, in a sentence, raised, raised twice */
static int set_of(int s) { return now[s < SS ? 0 : s - 1]; }
static int part(int s, int k) { return (em_px[set_of(s)] * k + 500) / 1000; }      /* thousandths of the letters' size */

static void ask(int set, int id, tx_glyph_t *g)
{
    switch(set) {
    case E15: tx_15(id, g, NULL, 0, 0, 0, 0, 0, NULL, 0); break;
    case E17: tx_17(id, g, NULL, 0, 0, 0, 0, 0, NULL, 0); break;
    case E19: tx_19(id, g, NULL, 0, 0, 0, 0, 0, NULL, 0); break;
    case E24: tx_24(id, g, NULL, 0, 0, 0, 0, 0, NULL, 0); break;
    default:  tx_28(id, g, NULL, 0, 0, 0, 0, 0, NULL, 0);
    }
}
#ifndef TEX_IN
bool tex_letters_line(int size) { return size < 2 || PART_QUIET(texm); }       /* maths in lines of words, or a size smaller: never the largest of its size */
bool tex_letters(int size)                 /* (the three smaller sets are the engine's own pack: every page has them) */
{
    unsigned want = 0;
    for(int k = 0; k < 6; k++) want |= 1u << sizes[size][k / 3][k % 3];
    return (!(want >> E24 & 1) || PART_QUIET(texm)) && (!(want >> E28 & 1) || PART_QUIET(texl));
}
#endif

//--- The list -------------------------------------------------------------------------------------------------------------------------

static tp_t *tp;
static int tn, tcap;
static bool bad;
/* V210TEXIN: a line that is typed (TEX_TYPED). What an item looks like depends on what stands before it alone, so that a key moves nothing to the left of
   the cursor; an empty box is drawn; the cursor's place and the lit run's ends are entries of the list like a letter (TP_HERE, TP_LIT), so they move with
   the fraction or the root they are in */
#ifdef TEX_IN
enum { typed = true };                  /* texin.c: this file once more, for the typed line alone, in a part of its own: a page that is read opens none of it, */
#define tex_measure texin_measure
#define tex_draw texin_draw
#define tex_x_of texin_x_of
#define tex_places texin_places
#define OPEN_PART() LATE(texin)
#else
enum { typed = false };                 /* ... and here the compiler leaves out what only a typed line has */
#define OPEN_PART() LATE(tex)
#endif
static bool times;                      /* × stays × (there is a vector or a matrix in the line) */
static cursor_t const *cur_;            /* where the cursor is, NULL: none */
static expr_t const *lit_;              /* what has the lit run: items lit_a to lit_b */
static int lit_a, lit_b;
static bool coloured;                   /* the line that is typed in: its brackets have Casio's colours, by depth */
static int depth;
static bool e_small;                    /* the whole line is a small one */
typedef struct { int w, h, d; } box_t;      /* h rows above the base line, d below it */

static tp_t *add(int kind, int id, int s, int x, int y, int w, int h)
{
    static tp_t none;
    if(tn == tcap) {
        int const c = tcap ? tcap * 2 : 96;
        tp_t *p = c > 6000 ? NULL : realloc(tp, (size_t)c * sizeof *p);
        if(!p) { bad = true; return &none; }
        tp = p; tcap = c;
    }
    tp[tn] = (tp_t){ (int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, (uint16_t)id, (uint8_t)set_of(s), (uint8_t)kind };
    return &tp[tn++];
}
static void move(int from, int dx, int dy) { for(int i = from; i < tn; i++) { tp[i].x = (int16_t)(tp[i].x + dx); tp[i].y = (int16_t)(tp[i].y + dy); } }
static void grow(box_t *b, box_t const *a, int dy)       /* b holds a, dy lower, too (its width is the caller's) */
{
    if(a->h - dy > b->h) b->h = a->h - dy;
    if(a->d + dy > b->d) b->d = a->d + dy;
}
static void rule(int s, int x, int y, int w, int h) { add(TP_RULE, 0, s, x, y, w, h); }
/* the place before item i of e is at x; b: what the cursor is as high as; wide: the item's width */
static void here(expr_t const *e, int i, int s, int x, box_t const *b, int wide)
{
    if(!typed) return;
    if(cur_ && cur_->e == e && cur_->pos == i) {
        int const em = em_px[set_of(s)], up = em * 19 / 28, low = e->n ? em * 4 / 28 : 0;       /* (an empty box: as high as that) */
        int const h = b && b->h > up ? b->h : up, d = b && b->d > low ? b->d : low;
        add(TP_HERE, wide, s, x, -h, s >= SS || e->small, h + d);
    }
    if(e == lit_ && (i == lit_a || i == lit_b)) add(TP_LIT, i == lit_b, s, x, 0, 0, 0);
}

//--- Letters --------------------------------------------------------------------------------------------------------------------------

enum { L_SLANT, L_UP, L_BOLD };
static tx_map_t const *mapped(uint16_t c)
{
    int lo = 0, hi = TX_CODES - 1;
    while(lo <= hi) { int const m = (lo + hi) / 2; if(tx_map[m].code == c) return &tx_map[m]; if(tx_map[m].code < c) lo = m + 1; else hi = m - 1; }
    return NULL;
}
/* one letter with its pen at x; over: how far a slanted one leans over its own width (a power is moved by that, an index isn't) */
static box_t glyph(int id, int s, int x, int kind, int *over)
{
    tx_glyph_t g;
    ask(set_of(s), id, &g);
    add(kind, id, s, x, 0, 0, 0);
    int const lean = g.x + g.w - g.adv;
    if(over) *over = lean > 0 ? lean : 0;
    return (box_t){ g.adv, -g.y, g.y + g.h };
}
static box_t letter(uint16_t c, int look, int s, int x, int *over)
{
    if(over) *over = 0;
    if(c == 0x7F50) { c = 'i'; look = look == L_UP ? L_UP : L_SLANT; }
    if(c == ' ') return (box_t){ part(s, 300), 0, 0 };
    /* x and y with a bar, x y p with a hat, in one character */
    static struct { uint16_t code, of; } const hats[] = { { 0xC2, 0x90 }, { 0xC3, 'y' }, { 0xCB, 0x90 }, { 0xCC, 'y' }, { 0x7FC7, 'p' } };
    for(int k = 0; k < 5; k++) if(hats[k].code == c) {
        box_t b = letter(hats[k].of, look, s, x, over);
        int const lean = part(s, 40);
        if(k < 2) { rule(s, x + 1 + lean, -b.h - 3, b.w - 2, 1); b.h += 3; }
        else {
            tx_glyph_t g;
            ask(set_of(s), TX_HAT, &g);
            int const up = b.h - em_xh[set_of(s)] + (k == 4);
            add(TP_LETTER, TX_HAT, s, x + (b.w - g.adv) / 2 + lean, -up, 0, 0);
            if(up - g.y > b.h) b.h = up - g.y;
        }
        return b;
    }
    tx_map_t const *m = mapped(c);
    if(m && look == L_BOLD && !m->it[L_BOLD]) return glyph(m->it[L_SLANT], s, x, TP_FAT, over);
    if(m) return glyph(m->it[look == L_BOLD && s >= SS && set_of(s) == E15 ? L_UP : look], s, x, look == L_BOLD && set_of(s) == E15 ? TP_FAT : TP_LETTER, over);
    if(typed) {                             /* (a sign of Casio's keys that print doesn't have: as Casio draws it) */
        if(c == 0x89 || c == 0x99) return letter(c == 0x89 ? '+' : '-', look, s, x, over);
        if(c == 0xE6F1) return letter('y', L_SLANT, s, x, over);
        if(c == 0x86) return glyph(TX_ROOT, s, x, TP_LETTER, over);
        if(c == 0x1C || c == 0xE5B1) return letter(c == 0x1C ? 'C' : 'P', L_UP, s, x, over);      /* 5C3: upright, so it isn't the letter C */
#ifdef M2_HOST
        if(getenv("SIM_TEXLOG")) fprintf(stderr, "TEXCASIO %x\n", c);
#endif
        bool const little = s >= SS || e_small;
        add(TP_CASIO, c, s, x, little ? -14 : -20, little, 0);
        return (box_t){ little ? 12 : 18, little ? 13 : 19, little ? 3 : 2 };
    }
    /* not one of TeX's here: in the words' letters */
    char one[3] = { (char)(c < 0x100 ? c : c >> 8), (char)(c < 0x100 ? 0 : c), 0 };
    bool const small = s >= SS;
    add(small ? TP_SMALLOTHER : TP_OTHER, c, s, x, 0, 0, 0);
    return (box_t){ (small ? rt_label_width(one, false) : rt_width(one, false)) + 1, small ? 10 : rt_base() - 2, 0 };
}

/* a name that a line of letters has without a bracket or quotes: cosθ, kcosx, x_max. How many of the n letters at t from its start stand upright: 0: none, all
   slanted; skip: that many slanted ones come first */
static int name_in(char const *t, int n, bool raised, int *skip)
{
    static char const fns[] = "arcsin\0arccos\0arctan\0arsinh\0arcosh\0artanh\0cosec\0sinh\0cosh\0tanh\0coth\0sech\0sin\0cos\0tan\0sec\0cot\0log\0ln\0";
    static char const whole[] = "max\0min\0mod\0exp\0det\0lim\0arg\0gcd\0hcf\0lcm\0Var\0Cov\0pH\0";
    static char const low[] = "in\0out\0on\0off\0rms\0ref\0th\0odd\0even\0eff\0total\0net\0";
    *skip = 0;
    if(n < 2) return 0;
    for(char const *f = whole; *f; f += strlen(f) + 1) if((int)strlen(f) == n && !memcmp(t, f, (size_t)n)) return n;
    if(raised) for(char const *f = low; *f; f += strlen(f) + 1) if((int)strlen(f) == n && !memcmp(t, f, (size_t)n)) return n;
    for(char const *f = fns; *f; f += strlen(f) + 1) {
        int const l = (int)strlen(f);
        if(l <= n && n - l < 3 && !memcmp(t, f, (size_t)l)) return l;
        if(l <= n && n - l < 4 && !memcmp(t + n - l, f, (size_t)l)) { *skip = n - l; return l; }
    }
    if(n < 4) return 0;
    for(int i = 1; i < n; i++) if(t[i] < 'a') return 0;          /* a word: "constant" */
    return n;
}
/* V210TEXIN: is the letter item i is one of a word (No Solution, Mat A, solve( letter by letter)? What is typed with ALPHA is a capital, whatever it is drawn as,
   so a word is a run with small letters in it */
static bool is_letter(expr_t const *e, int i)
{
    if(i < 0 || i >= e->n || e->it[i].kind != IT_CHAR) return false;
    int const c = e->it[i].code;
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
static bool of_word(expr_t const *e, int i)
{
    if(!is_letter(e, i)) return false;
    if(m2_spelled(e, i)) return true;
    int p = i, q = i + 1, low = 0, skip;
    while(is_letter(e, p - 1)) p--;
    while(is_letter(e, q)) q++;
    char t[24];
    int const n = q - p;
    if(n < 2 || n > 23) return n > 23;
    for(int k = 0; k < n; k++) { t[k] = (char)e->it[p + k].code; low += t[k] >= 'a'; }
    if(low < n - 1) return false;
    if(low < n) return n > 2 || !memcmp(t, "No", 2);
    bool const alone = p > 0 && e->it[p - 1].kind == IT_CHAR && e->it[p - 1].code == ' ' && q < e->n && e->it[q].kind == IT_CHAR && e->it[q].code == ' ';
    return n > 3 || alone || name_in(t, n, false, &skip) == n;
}
/* ... and is it a figure (or the sign before them) of a power of ten after Casio's one-character \xd7 10 (0x0F)? */
static bool of_ten(expr_t const *e, int i)
{
    int k = i;
    if(e->it[k].kind != IT_CHAR) return false;
    int const c = e->it[k].code;
    if(!((c >= '0' && c <= '9') || c == '-' || c == '+' || c == 0x87)) return false;
    if(c >= '0' && c <= '9') while(k > 0 && e->it[k - 1].kind == IT_CHAR && e->it[k - 1].code >= '0' && e->it[k - 1].code <= '9') k--;
    if(k > 0 && k <= i && e->it[k - 1].kind == IT_CHAR && (c >= '0' && c <= '9') && (e->it[k - 1].code == '-' || e->it[k - 1].code == '+' || e->it[k - 1].code == 0x87)) k--;
    return k > 0 && e->it[k - 1].kind == IT_CHAR && e->it[k - 1].code == 0x0F;
}
static int plain(expr_t const *e, int i)    /* the letter item i is, 0: none */
{
    if(e->it[i].kind != IT_CHAR || e->it[i].up) return 0;
    int const c = m2_shown_code(e, i);
    return c == 0x90 ? 'x' : (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ? c : 0;
}
/* a function's name is what comes next: TeX's own thin space stands before it, a typed one goes */
static bool name_next(expr_t const *e, int i, int b, bool raised)
{
    char t[8];
    int k = 0, skip;
    if(i < b && e->it[i].kind == IT_CHAR) { int const c = m2_shown_code(e, i); if(c >= TOK_SIN && c <= TOK_LN) return true; }
    while(k < 7 && i + k < b && plain(e, i + k)) { t[k] = (char)plain(e, i + k); k++; }
    return k < 6 && name_in(t, k, raised, &skip) && !skip;
}
/* [H⁺], [NO_2]: a concentration, its letters upright: it begins with a capital, and has only letters, numbers, charges */
static bool chemical(expr_t const *e, int a, int b)
{
    if(a >= b || e->it[a].kind != IT_CHAR || e->it[a].code < 'A' || e->it[a].code > 'Z') return false;
    for(int i = a; i < b; i++) {
        item_t const *it = &e->it[i];
        if(it->kind == IT_POW || (it->kind == IT_NOTE && it->code == ND_SUB)) continue;
        if(it->kind != IT_CHAR) return false;
        int const c = it->code;
        if(!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '(' || c == ')' || (c >= 0xE5C0 && c <= 0xE5DC) || (c >= 'a' && c <= 'z' && i > a && e->it[i - 1].kind == IT_CHAR && e->it[i - 1].code >= 'A' && e->it[i - 1].code <= 'Z')))
            return false;
    }
    return true;
}

//--- What stands beside what ------------------------------------------------------------------------------------------------------------

enum { ORD, OP, BIN, REL, OPEN, CLOSE, PUNCT, INNER, NONE };
static int class_of(int c)
{
    switch(c) {
    case '(': case '[': case '{': case 0xE869: case 0xE86B: case 0xE86D: return OPEN;
    case ')': case ']': case '}': case '!': case 0xE86A: case 0xE86C: case 0xE86E: return CLOSE;
    case ',': case ';': return PUNCT;
    case ':': case 0xE8EB: case 0xE8EC: case 0xE862: case 0xE87B: return REL;
    case '*': case 0xE6AA: case 0xE6C3: case 0xE6C4: case 0xE6CE: case 0xE6CF: case 0xE873: case 0x87: return BIN;
    case 0xE6DA: case 0xE6CB: case '/': case '~': return c == '~' ? REL : ORD;
    }
    if(c >= 0xE6D1 && c <= 0xE6D4) return BIN;
    int const k = m2_sign_kind((uint16_t)c);
    return k == 2 ? REL : k ? BIN : ORD;
}
/* the room between two of them: 1, 2, 3: a thin, a middle, a thick space; +4: not in what is raised */
static uint8_t const gaps[8][8] = {
    { 0, 1, 6, 7, 0, 0, 0, 5 }, { 1, 1, 0, 7, 0, 0, 0, 5 }, { 6, 6, 0, 0, 6, 0, 0, 6 }, { 7, 7, 0, 0, 7, 0, 0, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 1, 6, 7, 0, 0, 0, 5 }, { 5, 5, 0, 5, 5, 5, 5, 5 }, { 5, 1, 6, 7, 5, 0, 5, 5 } };
static int room(int l, int r, int s)
{
    if(l == NONE || r == NONE) return 0;
    int const g = gaps[l][r];
    if(g > 4 && s >= SS) return 0;
    static uint16_t const wide[] = { 0, 167, 222, 278 };
    return part(s, wide[g & 3]);
}

//--- Brackets, roots --------------------------------------------------------------------------------------------------------------------

/* a bracket as high as h above and d below, round the axis: c, or 0: none. Its pen at x; b: what it is as a box */
static box_t bracket(int c, int h, int d, int s, int x, bool open)
{
    int const set = set_of(s), em = em_px[set], ax = em_axis[set];
    int half = h - ax > d + ax ? h - ax : d + ax;            /* (as far above the axis as below it) */
    if(c != '|' && half <= em * 11 / 20 + 1) return letter((uint16_t)c, L_UP, s, x, NULL);
    if(c == '|' && half <= em / 2) half = em / 2;
    if(c != '|') half = half * 19 / 20 + 1;
    int const top = -ax - half + 1, high = 2 * half - 1;
    int w = 1, foot = em * 5 / 24;
    switch(c) {
    case '|': rule(s, x + 2, top, 1, high); w = 5; break;
    case '[': case ']':
        w = foot + 4;
        rule(s, open ? x + 2 : x + w - 3, top, 1, high);
        rule(s, open ? x + 3 : x + 1, top, foot - 1 + !open - !open, 1);
        rule(s, open ? x + 3 : x + 1, top + high - 1, foot - 1, 1);
        w += open ? 0 : 1;
        break;
    case '(': case ')':
        w = 4 + high / 9;
        if(w > em * 10 / 24) w = em * 10 / 24;
        add(open ? TP_OPEN : TP_CLOSE, 0, s, open ? x + 1 : x, top, w, high);
        w += 2;
        break;
    default:
        w = em * 9 / 24;
        add(open ? TP_BRACE : TP_ENDBRACE, 0, s, x + 1, top, w, high);
        w += 2;
    }
    return (box_t){ w, -top, top + high };
}

static box_t put(expr_t const *e, int a, int b, int s, int look, bool low);
static box_t slot(expr_t const *e, int s, int look, bool low)
{
    if(!e) return (box_t){ 0, 0, 0 };
    if(e->n || !typed) return put(e, 0, e->n, s, look, low);
    /* nothing typed in it yet: a box as large as a figure */
    int const em = em_px[set_of(s)], w = em * 13 / 28 + 1, h = em * 19 / 28;
    add(TP_BOX, 0, s, 1, -h, w, h);
    box_t const b = { w + 3, h + 1, 0 };
    here(e, 0, s, 0, NULL, w + 1);
    return b;
}
/* the brackets' colour from the list's entry on */
static void tint(int from, int deep) { if(coloured) for(int i = from; i < tn; i++) tp[i].set |= (uint8_t)((1 + deep % 5) << 4); }
static int up(int s) { return s < SS ? SS : SSS; }
static int thin_gap(int s) { int const g = part(s, 167); return g < 3 ? 3 : g; }
static bool is_name(int c) { return c >= TOK_BASE || (c >= 0xD000 && c < 0xE000); }      /* a key's or the Catalog's name, one item */

static box_t root(expr_t const *of, expr_t const *index, int s, int look)
{
    int const set = set_of(s), em = em_px[set], ax = em_axis[set];
    int lead = 0, at = tn;
    box_t n = { 0, 0, 0 };
    if(index) { n = slot(index, SSS, look, true); lead = n.w - em * 9 / 24; if(lead < 0) lead = 0; }
    int const end = tn, sign = em * 20 / 24;
    box_t r = slot(of, s, look, true);
    if(r.h < em_xh[set] + 1) r.h = em_xh[set] + 1;           /* (√x and √2 are much the same) */
    int const gap = s == SD ? em / 9 + 1 : 2, top = -r.h - gap - 1;
    int low = r.d + 1 + em / 24;
    if(low - top < em) low = top + em;                        /* the sign is never less than a letter with its tail */
    if(low < 2) low = 2;
    move(end, lead + sign, 0);
    add(TP_ROOT, 0, s, lead, top, sign, low - top);
    rule(s, lead + sign - 1, top, r.w + 2, 1);
    if(index) { int const y = low - (low - top) * 6 / 10 - n.d - 1; for(int i = at; i < end; i++) { tp[i].x = (int16_t)(tp[i].x + (n.w < em * 9 / 24 ? em * 9 / 24 - n.w : 0)); tp[i].y = (int16_t)(tp[i].y + y); } if(n.h - y > -top) { n.h = n.h - y; } else n.h = -top; }
    (void)ax;
    return (box_t){ lead + sign + r.w + 2, index && n.h > -top + 1 ? n.h : -top + 1, low };
}

/* what is over the bar is in the list from at on, what is under it from mid on */
static box_t stacked(int at, int mid, box_t n, box_t d, int s)
{
    int const ax = em_axis[set_of(s)], clear = s == SD ? 3 : 2;
    int w = (n.w > d.w ? n.w : d.w) + (s == SD ? 4 : 2);
    int ny = part(s, s == SD ? 600 : 400), dy = part(s, s == SD ? 640 : 360);
    if(ny < ax + clear + n.d) ny = ax + clear + n.d;
    if(dy < d.h + clear + 1 - ax) dy = d.h + clear + 1 - ax;
    for(int i = at; i < mid; i++) { tp[i].x = (int16_t)(tp[i].x + 1 + (w - n.w) / 2); tp[i].y = (int16_t)(tp[i].y - ny); }
    move(mid, 1 + (w - d.w) / 2, dy);
    rule(s, 1, -ax, w, 1);
    return (box_t){ w + 2, ny + n.h, dy + d.d };
}
static box_t fraction(expr_t const *over, expr_t const *under, int s, int look)
{
    int const inner = s < SS ? s + 1 : SSS, at = tn;
    box_t const n = slot(over, inner, look, false);
    int const mid = tn;
    box_t const d = slot(under, inner, look, true);
    return stacked(at, mid, n, d, s);
}

/* a matrix, or the rows of cases. round: ND_DET, ND_COL, ND_CASES, -1: [ ] */
static box_t grid(item_t const *it, int s, int look, int round)
{
    int const rows = it->code >> 8, cols = it->code & 255, set = set_of(s), em = em_px[set], ax = em_axis[set];
    int const between = round == ND_CASES ? em * 3 / 4 : s == SD ? em * 9 / 10 : em * 7 / 10, line = s == SD ? em * 21 / 20 : em * 19 / 20;
    int const c = round == ND_DET ? '|' : round == ND_COL ? '(' : round == ND_CASES ? '{' : '[';
    int wide[12] = { 0 }, first[37], y = 0, below = 0, h0 = 0, total = 0;
    box_t cell[36];
    if(cols > 12 || rows * cols > 36) { bad = true; return (box_t){ 0, 0, 0 }; }
    int const at = tn, in = s < SS ? ST : s;
    for(int i = 0; i < rows * cols; i++) {
        first[i] = tn;
        cell[i] = slot(m2_grid_cell(it, i), in, look, false);
        if(cell[i].w > wide[i % cols]) wide[i % cols] = cell[i].w;
    }
    first[rows * cols] = tn;
    for(int j = 0; j < cols; j++) total += wide[j] + (j ? between : 0);
    for(int r = 0; r < rows; r++) {
        int h = em * 13 / 20, d = em / 8;                        /* (a row of small letters has a figure's height too) */
        for(int j = 0; j < cols; j++) { box_t const *q = &cell[r * cols + j]; if(q->h > h) h = q->h; if(q->d > d) d = q->d; }
        if(r) y += below + h + 3 > line ? below + h + 3 : line; else h0 = h;
        below = d;
        for(int j = 0, x = 0; j < cols; x += wide[j++] + between) {
            int const i = r * cols + j, dx = x + (round == ND_CASES ? 0 : (wide[j] - cell[i].w) / 2);
            for(int k = first[i]; k < first[i + 1]; k++) { tp[k].x = (int16_t)(tp[k].x + dx); tp[k].y = (int16_t)(tp[k].y + y); }
        }
    }
    int const high = h0 + y + below, up_ = (high + 1) / 2 + ax;   /* round the axis */
    move(at, 0, h0 - up_);
    int const mid = tn;
    box_t l = bracket(c, up_ + 1, high - up_ + 1, s, 0, true);
    (void)mid;
    int const pad = em / 8 + (c == '|');
    for(int i = at; i < mid; i++) tp[i].x = (int16_t)(tp[i].x + l.w + pad);
    box_t o = { l.w + pad + total + pad, up_ + 1, high - up_ + 1 };
    if(l.h > o.h) o.h = l.h;
    if(l.d > o.d) o.d = l.d;
    if(round != ND_CASES) o.w += bracket(c == '(' ? ')' : c == '[' ? ']' : '|', up_ + 1, high - up_ + 1, s, o.w, false).w;
    return o;
}

/* a word in upright letters at x */
static box_t word(char const *t, int s, int x)
{
    box_t b = { 0, 0, 0 };
    for(; *t; t++) { box_t const g = letter((uint8_t)*t, L_UP, s, x + b.w, NULL); grow(&b, &g, 0); b.w += g.w; }
    return b;
}

//--- A run of items ---------------------------------------------------------------------------------------------------------------------

static int *marks;                          /* tex_x_of: where the items of the outermost run begin */
static int raised_of(int c)                 /* ² ₂ ⁺ ₋ as a character: what it is, and + 0x10000: below; 0: none of them */
{
    if(c >= 0xE5C0 && c <= 0xE5C9) return '0' + c - 0xE5C0;
    if(c >= 0xE5D0 && c <= 0xE5D9) return 0x10000 + '0' + c - 0xE5D0;
    if(c >= 0xE730 && c <= 0xE739) return 0x10000 + '0' + c - 0xE730;      /* (the small ones of u₂) */
    static struct { uint16_t c; uint8_t is, low; } const odd[] = { { 0xE5CB, '+', 0 }, { 0xE5CC, '-', 0 }, { 0xE5DB, '+', 1 }, { 0xE5DC, '-', 1 }, { 0xE5DD, 'x', 0 }, { 0xE5CD, '0', 1 }, { 0xE5CE, '1', 1 }, { 0xE5CF, '2', 1 }, { 0xE5DE, 'n', 1 },
        { 0xE82E, 'n', 0 }, { 0xE829, 'i', 0 }, { 0xE84C, 'x', 1 }, { 0xE840, 'i', 1 }, { 0xE83D, 'a', 1 }, { 0xE83C, 'T', 0 } };
    for(unsigned k = 0; k < sizeof odd / sizeof *odd; k++) if(odd[k].c == c) return odd[k].is + (odd[k].low ? 0x10000 : 0);
    return 0;
}
static bool lifted(item_t const *it) { return it->kind == IT_CHAR && (it->code == '\'' || it->code == 0xE6DD || it->code == 0x8C || it->code == 0x9C); }     /* a prime, a degree sign: small and high */
static bool is_script(item_t const *it)
{
    return it->kind == IT_POW || (it->kind == IT_NOTE && it->code == ND_SUB) || lifted(it) || (it->kind == IT_CHAR && raised_of(it->code)) || (typed && it->kind == IT_CHAR && it->code == 0xE5CA);
}

/* what is raised and lowered behind a thing that is n, from item i on: at x. over: how much further right the raised part stands; flat: the thing is one
   letter (its power stands as high as every letter's). The item after them; *w: how wide they are */
static int script_x[64];                /* V210TEXIN: where each of the last run's began, from the thing's end: the cursor's places among them */
static int scripts(expr_t const *e, int i, int b, box_t *n, int s, int look, bool low, int x, int over, bool flat, int *w)
{
    box_t hi = { 0, 0, 0 }, lo = { 0, 0, 0 };
    int const t = up(s), at = tn;
    int his = 0;                            /* (the raised ones are kept first in the list by a mark: their y is moved after) */
    uint8_t which[64];                      /* (not static: what is raised can have scripts of its own) */
    int groups = 0, start[64], began[64];
    for(; i < b && is_script(&e->it[i]); i++) {
        item_t const *it = &e->it[i];
        int const c = it->kind == IT_CHAR ? it->code : 0, r = c ? raised_of(c) : 0;
        if(typed && c && of_ten(e, i)) break;
        bool const below = r >> 16 || it->kind == IT_NOTE;
        box_t *const q = below ? &lo : &hi;
        if(groups == 63) { bad = true; break; }
        int const px = q->w;
        began[groups] = px;
        start[groups] = tn; which[groups++] = below;
        box_t g;
        if(c == 0xE5CA) { g = letter('-', L_UP, t, 0, NULL); box_t const one = letter('1', L_UP, t, g.w, NULL); grow(&g, &one, 0); g.w += one.w; }
        else if(it->kind == IT_CHAR) g = letter((uint16_t)(r ? (r & 0xffff) == 'x' ? 0x90 : r & 0xffff : c == 0x8C || c == 0x9C ? 0xE873 : 0xE6DD), look, t, 0, NULL);
        else g = slot(it->a, t, look == L_BOLD ? L_SLANT : look, below || low);
        move(start[groups - 1], px, 0);
        grow(q, &g, 0);
        q->w += g.w;
        his |= !below;
    }
    start[groups] = tn;
    bool const los = lo.w > 0;
    int const S = em_px[set_of(t)];
    int u = part(s, s == SD ? low ? 330 : 400 : low ? 270 : 320), v = part(s, his ? 230 : 170);
    if(!flat && n->h - S * 386 / 1000 > u) u = n->h - S * 386 / 1000;
    if(u < hi.d + part(s, 108)) u = hi.d + part(s, 108);
    if(!flat && n->d + S / 20 > v) v = n->d + S / 20;
    if(los && v < lo.h - part(s, 345)) v = lo.h - part(s, 345);
    if(los && his && (u - hi.d) + (v - lo.h) < 2) v = 2 - (u - hi.d) + lo.h;      /* two rows between them at least */
    for(int k = 0; k < groups; k++) for(int j = start[k]; j < start[k + 1]; j++) {
        tp[j].x = (int16_t)(tp[j].x + x + (which[k] ? 0 : over));
        tp[j].y = (int16_t)(tp[j].y + (which[k] ? v : -u));
    }
    (void)at;
    for(int k = 0; k < groups; k++) script_x[k] = began[k] + (which[k] ? 0 : over);
    if(his) grow(n, &hi, -u);
    if(los) grow(n, &lo, v);
    int const a_ = his ? over + hi.w : 0;
    *w = (a_ > lo.w ? a_ : lo.w) + 1;
    return i;
}

/* the bracket that closes the one item i opens: its item, -1: none */
static int closes(expr_t const *e, int i, int b, int c)
{
    int const end = c == '[' ? ']' : c == '{' ? '}' : ')';
    for(int k = i + 1, deep = 1; k < b; k++) {
        if(e->it[k].kind != IT_CHAR) continue;
        int const q = e->it[k].code;
        deep += c == '(' ? m2_opens(q) : q == c;
        if(q == end && !--deep) return k;
    }
    return -1;
}

static bool above_limits(int nd, int s) { return s == SD && nd != ND_INT; }
/* V210TEXIN: "r=1", "x→0": a template keeps the letter and where it starts apart. The letter NULL: x, eq 0: only what it starts from */
static box_t from_to(expr_t const *of, int eq, expr_t const *lo, int t, int look)
{
    if(!eq) return slot(lo, t, look, true);
    box_t n = of ? slot(of, t, look, true) : letter(0x90, look, t, 0, NULL), q;
    int at = tn;
    q = letter((uint16_t)eq, L_UP, t, n.w + 1, NULL);
    grow(&n, &q, 0);
    n.w += q.w + 2;
    at = tn;
    q = slot(lo, t, look, true);
    move(at, n.w, 0);
    grow(&n, &q, 0);
    n.w += q.w;
    return n;
}
/* a sum, a product, an integral, lim, with what belongs to it */
static box_t large(item_t const *it, int s, int look, expr_t const *of, int eq)
{
    int const nd = it->code, set = set_of(s), em = em_px[set], t = up(s);
    int over = 0;
    box_t n;
    expr_t const *const lo = nd == ND_LIM ? it->a : it->b, *const hi = nd == ND_LIM ? NULL : it->c;
    int const at = tn;
    if(nd == ND_LIM) n = word("lim", s, 0);
    else {
        bool const big = s == SD && em != 17;
        int const id = nd == ND_INT ? big ? TX_INT_BIG : TX_INT : nd == ND_SUM ? big ? TX_SUM_BIG : TX_SUM : big ? TX_PROD_BIG : TX_PROD;
        n = glyph(id, s, 0, TP_LETTER, &over);
        if(nd != ND_INT) over = 0;
    }
    int const mid = tn;
    if(above_limits(nd, s)) {
        box_t l = from_to(of, eq, lo, t, look);
        int const end = tn;
        box_t h = slot(hi, t, look, false);
        int w = n.w > l.w ? n.w : l.w;
        if(h.w > w) w = h.w;
        int const gap = nd == ND_LIM ? 2 : 3, ly = n.d + gap + l.h, uy = -n.h - gap - h.d;
        for(int i = at; i < mid; i++) tp[i].x = (int16_t)(tp[i].x + (w - n.w) / 2);
        for(int i = mid; i < end; i++) { tp[i].x = (int16_t)(tp[i].x + (w - l.w) / 2); tp[i].y = (int16_t)(tp[i].y + ly); }
        move(end, (w - h.w) / 2, uy);
        if(lo) grow(&n, &l, ly);
        if(hi) grow(&n, &h, uy);
        n.w = w;
        return n;
    }
    box_t l = from_to(of, eq, lo, t, look);
    int const end = tn;
    box_t h = slot(hi, t, look, false);
    int const S = em_px[set_of(t)];
    int ly = n.d + S / 20, uy = -(n.h - S * 420 / 1000), w = n.w;
    if(nd == ND_LIM) ly = part(s, 170);
    if(ly < l.h - part(s, 345)) ly = l.h - part(s, 345);
    if(-uy < h.d + 1) uy = -h.d - 1;
    if(lo && hi && (ly - l.h) - (uy + h.d) < 2) ly = uy + h.d + l.h + 2;        /* (two rows between them, as in scripts()) */
    for(int i = mid; i < end; i++) { tp[i].x = (int16_t)(tp[i].x + n.w + (nd != ND_INT)); tp[i].y = (int16_t)(tp[i].y + ly); }
    move(end, n.w + over + 1, uy);
    if(lo) { grow(&n, &l, ly); if(n.w + l.w + 1 > w) w = n.w + l.w + 1; }
    if(hi) { grow(&n, &h, uy); if(n.w + over + h.w + 1 > w) w = n.w + over + h.w + 1; }
    if(!lo && !hi && nd == ND_INT) w = n.w + over / 2;
    n.w = w;
    return n;
}

/* a thing with a line or dots over it */
static box_t accent(item_t const *it, int s, int look)
{
    int const nd = it->code, em = em_px[set_of(s)];
    box_t n = slot(it->a, s, nd == ND_LINE ? L_BOLD : look, true);
    int const lean = it->a->n == 1 && it->a->it[0].kind == IT_CHAR && look != L_UP ? em / 16 : 0;
    if(nd == ND_BAR) { rule(s, 1 + lean, -n.h - 3, n.w - 1 - (it->a->n == 1), 1); n.h += 4; }
    if(nd == ND_DOT || nd == ND_DOTS) {
        tx_glyph_t g;
        ask(set_of(s), mapped('.')->it[0], &g);
        int const y = -n.h - 2 - (g.y + g.h), step = g.w + (em > 20 ? 3 : 2), x = lean + (n.w - g.w) / 2 - g.x;
        for(int k = 0; k < (nd == ND_DOTS ? 2 : 1); k++) add(TP_LETTER, mapped('.')->it[0], s, x + (nd == ND_DOTS ? k * step - step / 2 : 0), y, 0, 0);
        n.h += 2 + g.h;
    }
    return n;
}

/* V210TEXIN: what only the keys make. ( ) round what a sum, a limit, d/dx is of, at x: b holds it too */
static void round_it(expr_t const *of, int s, int look, bool low, box_t *b)
{
    int const in0 = tn, deep = depth++;
    box_t const in = slot(of, s, look, low);
    int const mid = tn;
    box_t const l = bracket('(', in.h, in.d, s, b->w, true);
    tint(mid, deep);
    for(int k = in0; k < mid; k++) tp[k].x = (int16_t)(tp[k].x + b->w + l.w);
    int const end = tn;
    box_t const r = bracket(')', in.h, in.d, s, b->w + l.w + in.w, false);
    tint(end, deep);
    depth = deep;
    grow(b, &in, 0); grow(b, &l, 0); grow(b, &r, 0);
    b->w += l.w + in.w + r.w;
}
/* what is raised, right of b */
static void raise(expr_t const *of, int s, int look, bool low, box_t *b)
{
    int const at = tn;
    box_t const hi = slot(of, up(s), look, low);
    int u = part(s, s == SD ? low ? 330 : 400 : low ? 270 : 320);
    if(u < hi.d + part(s, 108)) u = hi.d + part(s, 108);
    move(at, b->w, -u);
    grow(b, &hi, -u);
    b->w += hi.w + 1;
}
/* a key's or a command's name, n bytes of Casio's codes; look: L_UP but for a letter with its index */
static box_t name_of(char const *t, int n, int s, int look)
{
    box_t b = { 0, 0, 0 };
    for(int i = 0; i < n; i++) {
        uint8_t const c1 = (uint8_t)t[i];
        bool const two = (c1 == 0x7F || (c1 >= 0xE5 && c1 <= 0xE8)) && i + 1 < n;
        uint16_t const c = two ? (uint16_t)(c1 << 8 | (uint8_t)t[++i]) : c1;
        int const r = raised_of(c), at = tn;
        if(c == 0xE5CA || r) {                              /* sin⁻¹ */
            int const v = up(s), dy = r >> 16 ? part(s, 170) : -part(s, s == SD ? 400 : 320);
            box_t m = letter(r ? (uint16_t)r : '-', look, v, 0, NULL);
            if(!r) { box_t const one = letter('1', L_UP, v, m.w, NULL); grow(&m, &one, 0); m.w += one.w; }
            move(at, b.w, dy);
            grow(&b, &m, dy);
            b.w += m.w + 1;
            continue;
        }
        box_t const g = letter(c == 0x90 ? 'x' : c == 0x7F50 ? 'i' : c, look, s, b.w, NULL);
        grow(&b, &g, 0);
        b.w += g.w;
    }
    return b;
}
/* the templates; false: it is none of them */
static bool template(item_t const *it, int s, int look, bool low, box_t *n, int *cl, int *after)
{
    int const em = em_px[set_of(s)], thin = part(s, 167);
    item_t as = { .kind = IT_NOTE, .b = it->b, .c = it->c };        /* (what large() reads) */
    int at;
    box_t q;
    switch(it->kind) {
    case IT_MIXED:
        *n = slot(it->a, s, look, low);
        at = tn;
        q = fraction(it->b, it->c, s, look);
        move(at, n->w + thin / 2, 0);
        grow(n, &q, 0);
        n->w += thin / 2 + q.w;
        *cl = INNER;
        return true;
    case IT_POWB:
        *n = slot(it->a, s, look, low);
        raise(it->b, s, look, low, n);
        return true;
    case IT_INTEG: {
        as.code = ND_INT;
        *n = large(&as, s, look, NULL, 0);
        n->w += thin;
        at = tn;
        q = slot(it->a, s, look, low);
        move(at, n->w, 0);
        grow(n, &q, 0);
        n->w += q.w + thin;
        q = letter('d', look, s, n->w, NULL);
        grow(n, &q, 0);
        n->w += q.w;
        at = tn;
        q = it->d ? slot(it->d, s, look, low) : letter(0x90, look, s, 0, NULL);
        move(at, n->w, 0);
        grow(n, &q, 0);
        n->w += q.w;
        *cl = OP; *after = ORD;
        return true; }
    case IT_SUM: case IT_LIM: {
        bool const lim = it->kind == IT_LIM;
        as.code = lim ? ND_LIM : it->code == 1 ? ND_PROD : ND_SUM;
        if(lim) { as.a = it->c; as.b = as.c = NULL; }
        else { as.b = it->c; as.c = it->d; }
        *n = large(&as, s, look, it->b, lim ? 0xE691 : '=');
        n->w += thin / 2;
        round_it(it->a, s, look, low, n);
        *cl = OP; *after = CLOSE;
        return true; }
    case IT_DERIV: {
        int const v = s < SS ? s + 1 : SSS, times_ = it->code >= 2 && it->code <= 9 ? it->code : 0;
        box_t two = { 0, 0, 0 };
        #define TWICE(b) if(times_) { int const at_ = tn; two = letter((uint16_t)('0' + times_), L_UP, up(v), 0, NULL); move(at_, (b).w, -part(v, 320)); grow(&(b), &two, -part(v, 320)); (b).w += two.w + 1; }
        at = tn;
        box_t over = letter('d', look, v, 0, NULL);
        TWICE(over)
        int const mid = tn;
        box_t under = letter('d', look, v, 0, NULL);
        int const at2 = tn;
        q = it->d ? slot(it->d, v, look, true) : letter(0x90, look, v, 0, NULL);
        move(at2, under.w, 0);
        grow(&under, &q, 0);
        under.w += q.w;
        TWICE(under)
        *n = stacked(at, mid, over, under, s);
        round_it(it->a, s, look, low, n);
        if(it->b) {                                         /* |x=2 */
            at = tn;
            q = from_to(it->d, '=', it->b, up(s), look);
            int const v_ = part(s, 330) + (q.h > em / 3 ? (q.h - em / 3) / 2 : 0);
            move(at, n->w + 6, v_);
            int const top = -part(s, 750), end = v_ + q.d + 1;
            rule(s, n->w + 3, top, 1, end - top);
            grow(n, &q, v_);
            if(end > n->d) n->d = end;
            if(-top > n->h) n->h = -top;
            n->w += 6 + q.w + 1;
        }
        *cl = INNER; *after = CLOSE;
        return true; }
    }
    return false;
}

static box_t put(expr_t const *e, int a, int b, int s, int look, bool low)
{
    box_t o = { 0, 0, 0 }, left = { 0, 0, 0 };              /* left: the item before, for the cursor beside it */
    int x = 0, was = NONE, bars = 0, bar = 0;
    bool integral = false, words = false;
    int *const mark = marks;
    marks = NULL;
    for(int i = a; i < b; i++) {
        if(e->it[i].kind == IT_CHAR && e->it[i].code == '|') bars++;
        else if(e->it[i].kind == IT_NOTE && e->it[i].code == ND_INT) integral = true;
    }
    if(!typed && b - a > 3 && plain(e, a) == 'd' && plain(e, a + 1) && e->it[a + 2].kind == IT_CHAR && e->it[a + 2].code == '=') integral = true;      /* dx=2u du */
    for(int i = a; i < b && !bad; ) {
        item_t const *it = &e->it[i];
        int const from = i, at = tn;
        int cl = ORD, after = -1, over = 0, before = 0;     /* after: what it is to the next one, where that isn't cl: sin( ) begins as a name, ends as a bracket */
        bool flat = false, spaced = false;
        box_t n = { 0, 0, 0 };
        i++;
        switch(it->kind) {
        case IT_CHAR: {
            int const c = m2_shown_code(e, i - 1);
            char const *name = NULL;
            if(typed && of_ten(e, from)) {                               /* 2ᴇ3: 2·10 and a raised 3 */
                int const u = part(s, s == SD ? 400 : 320);
                n = letter((uint16_t)(c == 0x87 ? '-' : c), L_UP, up(s), 0, NULL);
                move(at, 0, -u);
                n.h += u; n.d -= u;
                if(n.d < 0) n.d = 0;
                break;
            }
            if(is_script(it)) { i--; flat = true; break; }              /* (one with nothing before it) */
            if(typed && (c == 0x0F || c == 0xE6F4 || c == 0xE6F5 || (c >= 0xE6FC && c <= 0xE6FE))) {     /* Casio's \xd7 10, one character or two */
                if(c == 0xE6F5 || c == 0xE6FD || c == 0xE6FE) {              /* (E6FE: an answer's, with the power's minus) */
                    n = letter('0', L_UP, s, 0, NULL);
                    flat = true;
                    if(c == 0xE6FE) {
                        int const st = tn, u = part(s, s == SD ? low ? 330 : 400 : low ? 270 : 320);
                        box_t const m = letter('-', L_UP, up(s), 0, NULL);
                        move(st, n.w, -u);
                        grow(&n, &m, -u);
                        n.w += m.w;
                    }
                    break;
                }
                n = letter(times ? 0xA9 : 0xE6AA, L_UP, s, 0, NULL);
                n.w += thin_gap(s);
                box_t q = letter('1', L_UP, s, n.w, NULL);
                grow(&n, &q, 0); n.w += q.w;
                if(c == 0x0F) { q = letter('0', L_UP, s, n.w, NULL); grow(&n, &q, 0); n.w += q.w; }
                before = was == NONE ? 0 : thin_gap(s);
                break;
            }
            char const *const full = typed && is_name(c) ? m2_token_text((uint16_t)c) : NULL;      /* (after what is drawn nothing asks for another) */
            int const long_ = full ? (int)strlen(full) : 0;
            bool const opens = long_ && full[long_ - 1] == '(';
            if(full && !opens) {                                        /* Ans */
                /* Recursion's u and its index: a letter for a number, as in the row's own name */
                bool index = long_ >= 3 && full[0] >= 'a' && full[0] <= 'z';
                for(int k = 1; k < long_ && index; k += 2) index = (uint8_t)full[k] == 0xE5 && k + 1 < long_ && raised_of(0xE500 | (uint8_t)full[k + 1]) >> 16;
                n = name_of(full, long_, s, index || long_ == 1 ? look : L_UP);
                flat = true;
                break;
            }
            if(!typed && c >= TOK_BASE) {                                     /* sin( and the like: the name, then its bracket below */
                static char const *const names[] = { [TOK_SIN - TOK_BASE] = "sin", [TOK_COS - TOK_BASE] = "cos", [TOK_TAN - TOK_BASE] = "tan", [TOK_LOG - TOK_BASE] = "log", [TOK_LN - TOK_BASE] = "ln",
                    [TOK_ASIN - TOK_BASE] = "sin", [TOK_ACOS - TOK_BASE] = "cos", [TOK_ATAN - TOK_BASE] = "tan" };
                if(c > TOK_LN || !(name = names[c - TOK_BASE])) { bad = true; break; }
            }
            if(name || opens || c == '(' || c == '[' || c == '{') {
                bool const named = name || opens;
                int const open = named ? '(' : c, shut = closes(e, i - 1, b, open), end = shut < 0 && typed ? b : shut, deep = depth;
                int px = 0;
                if(opens) { n = name_of(full, long_ - 1, s, L_UP); px = n.w + (s < SS); cl = OP; }
                else if(name) {
                    n = word(name, s, 0);
                    if(c >= TOK_ASIN && c <= TOK_ATAN) {            /* sin⁻¹ */
                        int const st = tn, t = up(s);
                        box_t m = letter('-', L_UP, t, 0, NULL), one = letter('1', L_UP, t, m.w, NULL);
                        int const u = part(s, s == SD ? 400 : 320);
                        grow(&m, &one, 0); m.w += one.w;
                        move(st, n.w, -u);
                        grow(&n, &m, -u);
                        n.w += m.w + 1;
                    }
                    px = n.w + (s < SS);
                    cl = OP;
                }
                if(end < 0) { box_t const g = letter((uint16_t)open, L_UP, s, px, NULL); grow(&n, &g, 0); n.w = px + g.w; if(!named) cl = OPEN; break; }
                /* what is inside, then the brackets round it */
                int const st = tn;
                if(open == '(') depth++;
                box_t in = put(e, i, end, s, open == '[' && !typed && chemical(e, i, end) ? L_UP : look, low);
                depth = deep;
                int const mid = tn;
                box_t l = bracket(open, in.h, in.d, s, px, true);
                if(open == '(') tint(mid, deep);
                for(int k = st; k < mid; k++) tp[k].x = (int16_t)(tp[k].x + px + l.w);
                if(mark) mark[end] = px + l.w + in.w;                  /* (made whole below: + x) */
                int const last = tn;
                box_t r = { 0, 0, 0 };                                  /* (V210TEXIN: one still open holds the rest of the line) */
                if(shut >= 0) r = bracket(open == '(' ? ')' : open == '[' ? ']' : '}', in.h, in.d, s, px + l.w + in.w, false);
                if(open == '(') tint(last, deep);
                grow(&n, &in, 0); grow(&n, &l, 0); grow(&n, &r, 0);
                n.w = px + l.w + in.w + r.w;
                flat = l.h <= em_px[set_of(s)];
                i = shut >= 0 ? end + 1 : b;
                if(!named) cl = CLOSE;
                after = CLOSE;
                if(mark) for(int k = from + 1; k <= end; k++) mark[k] = -1;     /* (inside it: not a place to begin a row) */
                break;
            }
            int const p = plain(e, i - 1);
            if(p && typed && of_word(e, from)) { n = letter((uint16_t)c, L_UP, s, 0, NULL); flat = true; break; }
            if(p && look == L_SLANT && !typed) {                              /* a run of letters: is there a name in it? */
                char t[24];
                int k = 0, skip;
                if(from == a || !plain(e, from - 1) || spaced) {
                    while(k < 23 && from + k < b && plain(e, from + k)) { t[k] = (char)plain(e, from + k); k++; }
                    int const len = name_in(t, k, s >= SS, &skip);
                    if(len) {
                        for(int q = 0; q < skip; q++) { box_t const g = letter((uint16_t)m2_shown_code(e, from + q), look, s, n.w, NULL); grow(&n, &g, 0); if(mark && q) mark[from + q] = -1; n.w += g.w; }
                        if(skip) n.w += part(s, 167);
                        for(int q = skip; q < skip + len; q++) { box_t const g = letter((uint8_t)(t[q] == 'x' ? 'x' : t[q]), L_UP, s, n.w, NULL); grow(&n, &g, 0); if(mark && q) mark[from + q] = -1; n.w += g.w; }
                        i = from + skip + len;
                        cl = OP;
                        if(i < b && plain(e, i)) {                    /* cosx: the x is a letter again */
                            n.w += part(s, 167);
                            for(; i < from + k; i++) { box_t const g = letter((uint16_t)m2_shown_code(e, i), look, s, n.w, &over); grow(&n, &g, 0); if(mark) mark[i] = -1; n.w += g.w; }
                            after = ORD;
                        }
                        if(skip) { after = after < 0 ? OP : after; cl = ORD; }
                        flat = true;
                        break;
                    }
                }
                if(p == 'd' && integral && from > a && i < b && e->it[i].kind == IT_CHAR && e->it[i].code != ' ' && class_of(e->it[i].code) == ORD && was != BIN && was != REL) before = part(s, 167);     /* ... du */
            }
            if(it->up && !(c == '~' && !(i < b && e->it[i].up))) {      /* (X "~" N(0,1): a sign, not a word)   "words": as they are, with a space round them */
                int k = from;
                while(k < b && e->it[k].kind == IT_CHAR && e->it[k].up) k++;
                int const c1 = m2_shown_code(e, from), c2 = k - from > 1 ? m2_shown_code(e, k - 1) : 0;
                spaced = k - from > 1 && c1 >= 'a' && c1 <= 'z' && c2 != ' ';
                for(int q = from; q < k; q++) {
                    int const u = e->it[q].code, r = raised_of(u), st = tn, dy = !r ? 0 : r >> 16 ? part(s, 170) : -part(s, 350);      /* ("m s⁻¹") */
                    box_t const g = letter((uint16_t)(r ? r & 0xffff : u == 0x90 ? 'x' : u), L_UP, r ? up(s) : s, n.w, NULL);
                    if(r) move(st, 0, dy);
                    grow(&n, &g, dy);
                    n.w += g.w;
                    if(mark && q > from) mark[q] = -1;
                }
                i = k;
                flat = true;
                item_t const *const p1 = from > a ? &e->it[from - 1] : NULL;
                if(!spaced && p1 && c1 != ' ' && !p1->up && (p1->kind == IT_POW || (p1->kind == IT_CHAR && p1->code >= '0' && p1->code <= '9'))) before = part(s, 167);      /* 9 "N": a unit */
                break;
            }
            cl = c == 0x89 || c == 0x99 ? BIN : class_of(c);
            if(!typed && c == ' ' && (was == PUNCT || was == OP || name_next(e, i, b, s >= SS))) { if(mark) mark[from] = x; continue; }
            if(typed && c == '|') { n = letter('|', L_UP, s, 0, NULL); cl = ORD; break; }
            if(c == '|' && bars == 1) { before = part(s, 167); rule(s, 1, -part(s, 740), 1, part(s, 980)); n = (box_t){ 3 + before, part(s, 740), part(s, 240) }; break; }
            if(c == '|' && !(bars & 1)) cl = bar++ & 1 ? CLOSE : OPEN;      /* |-3|: its minus is a sign */
            if(cl == BIN && (was == NONE || was == BIN || was == REL || was == OPEN || was == PUNCT || was == OP || (i == b && !typed))) cl = ORD;     /* a sign, not a sum */
            if(typed && (c == 0x1C || c == 0xE5B1)) cl = OP;            /* 5C3: a thin space round it */
            if(typed && c == 0x87) {                                     /* Casio's (-): a sign. After a figure (2-3 is 2 times -3) it is a short one, or it read as a minus */
                bool const mul = was == ORD || was == CLOSE || was == INNER;
                cl = ORD;
                n = letter('-', L_UP, mul ? up(s) : s, 0, NULL);
                if(mul) move(at, 1, em_axis[set_of(up(s))] - em_axis[set_of(s)] - 3);
                n.w += mul;
                flat = true;
                break;
            }
            if(c == 0xA9 && (typed || m2_tex_dot) && !times) {           /* the times sign as a dot: half way up, and room round it in a power too, or 2·5 read as 2.5 */
                if(s >= SS) before = thin_gap(s);
                n = letter(0xE6AA, L_UP, s, 0, NULL);
                if(s >= SS) n.w += thin_gap(s);
                flat = true;
                break;
            }
            n = letter((uint16_t)c, look == L_BOLD && !((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == 0x90 || (c >= 0xE640 && c < 0xE659)) ? L_UP : look, s, 0, &over);
            flat = true;
            break; }
        case IT_FRAC: n = fraction(it->a, it->b, s, look); cl = INNER; break;
        case IT_SQRT: n = root(it->a, NULL, s, look); break;
        case IT_NROOT: n = root(it->b, it->a, s, look); break;
        case IT_ABS: {
            box_t const in = slot(it->a, s, look, low);
            int const mid = tn;
            box_t const l = bracket('|', in.h, in.d, s, 0, true);
            for(int k = at; k < mid; k++) tp[k].x = (int16_t)(tp[k].x + l.w);
            box_t const r = bracket('|', in.h, in.d, s, l.w + in.w, false);
            n = l;
            grow(&n, &in, 0); grow(&n, &r, 0);
            n.w = l.w + in.w + r.w;
            cl = CLOSE;
            break; }
        case IT_LOGB: {
            n = word("log", s, 0);
            int const st = tn, v = part(s, 200);
            box_t const base = slot(it->a, up(s), look, true);
            move(st, n.w, v);
            n.w += base.w + 1;
            round_it(it->b, s, look, low, &n);
            flat = n.h <= em_px[set_of(s)];
            grow(&n, &base, v);
            cl = OP; after = CLOSE;
            break; }
        case IT_GRID: n = grid(it, s, look, -1); cl = INNER; break;
        case IT_POW: i--; flat = true; break;
        case IT_NOTE:
            switch(it->code) {
            case ND_SUB: i--; flat = true; break;
            case ND_LIM: case ND_INT: case ND_SUM: case ND_PROD: n = large(it, s, look, NULL, 0); cl = OP; break;
            case ND_DET: case ND_COL: case ND_CASES:
                if(!it->a || !it->a->n || it->a->it[0].kind != IT_GRID) { bad = true; break; }
                n = grid(&it->a->it[0], s, look, it->code); cl = INNER; break;
            case ND_ENDS: {
                box_t const in = slot(it->a, s, look, low);
                int const mid = tn, h = in.h > part(s, 750) ? in.h + 1 : part(s, 750), d = in.d > part(s, 250) ? in.d + 1 : part(s, 250);
                box_t const l = bracket('[', h, d, s, 0, true);
                for(int k = at; k < mid; k++) tp[k].x = (int16_t)(tp[k].x + l.w + 1);
                box_t const r = bracket(']', h, d, s, l.w + in.w + 2, false);
                n = l;
                grow(&n, &in, 0); grow(&n, &r, 0);
                n.w = l.w + in.w + 2 + r.w;
                int const t = up(s), S = em_px[set_of(t)], st = tn;
                box_t const lo = slot(it->b, t, look, true);
                int const st2 = tn;
                box_t const hi = slot(it->c, t, look, false);
                int const u = n.h - S * 45 / 100, v0 = n.d + S / 8, v1 = 2 - u + hi.d + lo.h, v = it->b && it->c && v1 > v0 ? v1 : v0;       /* (two rows between them) */
                for(int k = st; k < st2; k++) { tp[k].x = (int16_t)(tp[k].x + n.w); tp[k].y = (int16_t)(tp[k].y + v); }
                move(st2, n.w, -u);
                if(it->b) grow(&n, &lo, v);
                if(it->c) grow(&n, &hi, -u);
                n.w += (lo.w > hi.w ? lo.w : hi.w) + 1;
                cl = CLOSE;
                break; }
            default: n = accent(it, s, look); flat = it->code == ND_LINE; break;
            }
            break;
        default:
            if(!typed || !template(it, s, look, low, &n, &cl, &after)) bad = true;
        }
        box_t const bare = n;
        int const bare_i = i;
        if(i < b && is_script(&e->it[i]) && !(typed && of_ten(e, i))) {
            int w;
            int const k = i;
            i = scripts(e, i, b, &n, s, look, low, n.w, over, flat, &w);
            n.w += w;
            if(mark) for(int q = k; q < i; q++) mark[q] = -1;
        }
        else if(over > 1 && cl == ORD && i < b && e->it[i].kind == IT_CHAR && !plain(e, i)) n.w += over / 2;     /* (f( and V): a lean that would touch what is next) */
        int gap = room(was, cl == CLOSE && it->kind != IT_CHAR ? ORD : it->kind == IT_CHAR && cl == CLOSE && it->code != ')' && it->code != ']' && it->code != '}' && it->code != '!' ? OPEN : cl, s) + before;
        if((words || spaced) && was != NONE && gap < part(s, 280)) gap = part(s, 280);
        if(was == OP && it->kind == IT_CHAR && it->code == '(' && from > a && e->it[from - 1].kind == IT_NOTE && e->it[from - 1].code == ND_INT && n.h > part(s, 900)) gap += part(s, 140);       /* V210WORKING: a tall bracket touched the ∫ */
        words = spaced;
        x += gap;
        move(at, x, 0);
        if(typed) {                         /* the place before it: in the middle of the gap. A line's first is as high as what comes after it */
            if(from > a) here(e, from, s, x - gap / 2, &left, n.w);
            else here(e, from, s, x, a ? NULL : &n, n.w);
            for(int k = bare_i; k < i; k++) here(e, k, s, k == bare_i ? x + bare.w : x + bare.w + script_x[k - bare_i < 63 ? k - bare_i : 63], k == bare_i ? &bare : &n, 6);
            left = n;
        }
        if(mark) { mark[from] = x; for(int k = from + 1; k < i; k++) if(mark[k] > 0) mark[k] += x; }
        grow(&o, &n, 0);
        x += n.w;
        was = after < 0 ? cl : after;
    }
    if(mark) mark[b] = x;
    if(typed) {
        if(b > a && was != NONE) x += room(was, ORD, s);              /* (the room behind a + is there before what comes next) */
        here(e, b, s, x, b > a ? &left : NULL, 0);
        if(e == lit_ && !a && b == e->n) {
            int const em = em_px[set_of(s)], h = o.h + 1 > em * 20 / 28 ? o.h + 1 : em * 20 / 28, d = o.d + 1 > em * 6 / 28 ? o.d + 1 : em * 6 / 28;
            add(TP_LITBOX, 0, s, 0, -h, x, h + d);
        }
    }
    o.w = x;
    return o;
}

//--- Asked by math2d.c -----------------------------------------------------------------------------------------------------------------------

#ifdef TEX_IN
/* A vector or a matrix in the line e is in (a slot is measured alone too): × and · are two things there, and × stays × */
static bool vectors(expr_t const *e)
{
    if(!e) return false;
    for(int i = 0; i < e->n; i++) {
        item_t const *it = &e->it[i];
        if(it->kind == IT_GRID || (it->kind == IT_NOTE && (it->code == ND_LINE || it->code == ND_COL))) return true;
        if(it->kind != IT_CHAR) { if(vectors(it->a) || vectors(it->b) || vectors(it->c) || vectors(it->d)) return true; continue; }
        int const c = it->code;
        if(is_name(c)) {
            char const *t = m2_token_text((uint16_t)c);
            if(!memcmp(t, "Mat", 3) || !memcmp(t, "Vct", 3) || !memcmp(t, "Cross", 5) || !memcmp(t, "DotP", 4)) return true;
        }
        if((c == 'V' || c == 'M') && i + 2 < e->n && e->it[i + 1].kind == IT_CHAR && e->it[i + 2].kind == IT_CHAR && e->it[i + 2].code == 't' && e->it[i + 1].code == (c == 'V' ? 'c' : 'a')) return true;
    }
    return false;
}
bool tex_vectors(expr_t const *e)
{
    while(e && e->parent) e = e->parent;
    return vectors(e);
}
static bool has_times(expr_t const *e)
{
    for(int i = 0; e && i < e->n; i++) {
        item_t const *it = &e->it[i];
        if(it->kind == IT_CHAR ? it->code == 0xA9 || it->code == 0x0F || it->code == 0xE6F4 || it->code == 0xE6FC : has_times(it->a) || has_times(it->b) || has_times(it->c) || has_times(it->d)) return true;
    }
    return false;
}
#endif
static box_t all(expr_t const *e, int size)
{
#ifdef TEX_IN
    e_small = e->small;
    times = has_times(e) && tex_vectors(e);
#endif
    depth = 0;
    now = sizes[typed || size > e->less ? size - (typed ? 0 : e->less) : 0][e->small];
    tn = 0;
    bad = false;
    if(typed && !e->n) return slot(e, e->small ? ST : SD, L_SLANT, false);
    return put(e, 0, e->n, e->small ? ST : SD, L_SLANT, false);
}
bool tex_measure(expr_t const *e, int size, int *w, int *up_, int *down)
{
    OPEN_PART();
    box_t const b = all(e, size);
    int const base = e->small ? TEX_BASE_SMALL : TEX_BASE;
    *w = b.w; *up_ = b.h - base; *down = b.d + base;
    if(typed) {                             /* (a bracket is a row higher and lower than the letters: the same line) */
        int const least = e->small ? TEX_TYPED_DOWN_SMALL : TEX_TYPED_DOWN;
        if(*up_ < 2) *up_ = 0;
        if(*down < least + 2) *down = least;
    }
#ifdef M2_HOST
    if(getenv("SIM_TEXLOG")) fprintf(stderr, "TEX %d %d %d %d\n", !bad, b.w, b.h, b.d);        /* (tests/v210textest.py) */
#endif
    return !bad;
}
bool tex_x_of(expr_t const *e, int size, int i, int *x)
{
    OPEN_PART();
    int *const m = calloc((size_t)e->n + 1, sizeof *m);
    if(!m) return false;
    marks = m;
    all(e, size);
    marks = NULL;
    while(i > 0 && m[i] < 0) i--;
    *x = m[i];
    free(m);
    return !bad;
}

bool tex_places(expr_t const *e, int size, int *x)
{
    OPEN_PART();
    memset(x, 0, ((size_t)e->n + 1) * sizeof *x);
    marks = x;
    box_t const b = all(e, size);
    marks = NULL;
    x[e->n] = b.w;
    return !bad;
}

static tclip_t const *cl_;
static uint16_t ink;
static void dot(int x, int y, int k)        /* k: 0 to 32 */
{
    if(k <= 0 || x < cl_->x0 || x > cl_->x1 || y < cl_->y0 || y > cl_->y1) return;
    uint16_t *const p = gint_vram + DWIDTH * y + x;
    *p = k >= 32 ? ink : theme_blend(ink, *p, k);
}
static void across(int y, int x0, int x1, int part32)     /* from x0 to x1, in 1/256 of a pixel; part32: how much of the row (32: all) */
{
    for(int x = x0 >> 8; x << 8 < x1; x++) {
        int const a = x0 > x << 8 ? x0 : x << 8, b = x1 < (x + 1) << 8 ? x1 : (x + 1) << 8;
        dot(x, y, (b - a) * part32 >> 8);
    }
}
static void fill(int x, int y, int w, int h)
{
    for(int j = y < cl_->y0 ? cl_->y0 : y; j < y + h && j <= cl_->y1; j++)
        for(int i = x < cl_->x0 ? cl_->x0 : x; i < x + w && i <= cl_->x1; i++) gint_vram[DWIDTH * j + i] = ink;
}
/* a straight stroke from x0, y0 down to x1, y1 (1/256), thick across */
static void stroke(int x0, int y0, int x1, int y1, int thick)
{
    if(y1 <= y0) return;
    for(int y = y0 >> 8; y << 8 < y1; y++) {
        int const a = y0 > y << 8 ? y0 : y << 8, b = y1 < (y + 1) << 8 ? y1 : (y + 1) << 8;
        int const xa = x0 + (int)((int64_t)(x1 - x0) * (a - y0) / (y1 - y0)), xb = x0 + (int)((int64_t)(x1 - x0) * (b - y0) / (y1 - y0));
        int const l = xa < xb ? xa : xb, r = xa < xb ? xb : xa, w = r - l;
        /* (the row's part of a slanted stroke: its ends fade over the way it moves in the row) */
        int const full = (b - a) >> 3;
        if(w < 128) { across(y, (xa + xb) / 2 - thick / 2, (xa + xb) / 2 + thick / 2, full); continue; }
        for(int x = (l - thick / 2) >> 8; x << 8 < r + thick / 2; x++) {
            int sum = 0;
            for(int k = 0; k < 8; k++) {
                int const m = l + (w * (2 * k + 1) >> 4), p = m - thick / 2 > x << 8 ? m - thick / 2 : x << 8, q = m + thick / 2 < (x + 1) << 8 ? m + thick / 2 : (x + 1) << 8;
                if(q > p) sum += q - p;
            }
            dot(x, y, (sum >> 3) * full >> 8);
        }
    }
}
/* ( ) { }: a row at a time, their middle line a curve, thick where it is upright, thin at its ends */
static void curved(tp_t const *q, int X, int Y, bool bold)
{
    int const em = em_px[q->set & TP_SET], thick = em * 22 + (bold ? 160 : 0), thin = em * 9 + 40 + (bold ? 130 : 0), W = (q->w << 8) - thick;
    bool const brace = q->kind >= TP_BRACE, mirror = q->kind == TP_CLOSE || q->kind == TP_ENDBRACE;
    int const r = brace ? q->h / 2 > em / 2 ? em / 2 : q->h / 2 : 0;
    for(int j = 0; j < q->h; j++) {
        int lo = 1 << 20, hi = -lo, t = 0;
        for(int k = 0; k < 2; k++) {                          /* the row's upper and lower edge */
            int c, f;                                       /* the curve there; how thick, of 256 */
            int const y2 = 2 * (j + k) - q->h;
            if(!brace) {
                int const u = (y2 < 0 ? -y2 : y2) * 256 / q->h, uu = u * u >> 8;      /* 0 in the middle, 256 at the ends */
                c = W * ((uu * 3 + (uu * uu >> 8)) >> 2) >> 8;
                f = 256 - uu;
            }
            else {
                int const e1 = j + k < q->h - j - k ? j + k : q->h - j - k, m1 = (y2 < 0 ? -y2 : y2) / 2;       /* from the nearer end, from the middle */
                int const a = e1 < r ? (r - e1) * 256 / r : 0, b = m1 < r ? (r - m1) * 256 / r : 0;
                c = W / 2 + (W / 2 * (a * a >> 8) >> 8) - (W / 2 * (b * b >> 8) >> 8);
                f = 256 - (a * a >> 8) - (b * b >> 8);
                if(f < 0) f = 0;
            }
            if(c < lo) lo = c;
            if(c > hi) hi = c;
            t += thin + ((thick - thin) * f >> 8);
        }
        t /= 2;
        int const mid = (thick - t) / 2, a = lo + mid, b = hi + mid + t, x = X << 8;
        int const most = b - a > t ? 32 * t / (b - a) + (32 - 32 * t / (b - a)) / 3 : 32;      /* (where it runs across a row: greyer) */
        if(mirror) across(Y + j, x + (q->w << 8) - b, x + (q->w << 8) - a, most);
        else across(Y + j, x + a, x + b, most);
    }
}
static void letters(int set, int x, int y, uint16_t color, tclip_t const *clip, bool bold)     /* set: with its colour */
{
    switch(set & TP_SET) {
    case E15: tx_15(0, NULL, tp, tn, set, x, y, color, clip, bold); break;
    case E17: tx_17(0, NULL, tp, tn, set, x, y, color, clip, bold); break;
    case E19: tx_19(0, NULL, tp, tn, set, x, y, color, clip, bold); break;
    case E24: tx_24(0, NULL, tp, tn, set, x, y, color, clip, bold); break;
    default:  tx_28(0, NULL, tp, tn, set, x, y, color, clip, bold);
    }
}
static uint16_t const by_depth[5] = { 0x001f, 0xf800, 0x07e0, 0xf81f, 0x0000 };      /* (math2d.c's, measured) */
static void put_out(int x, int y, uint16_t color, tclip_t const *clip, bool bold, bool one)      /* one: all in color, the brackets too */
{
    cl_ = clip;
    unsigned sets[6] = { 0 };
    for(int i = 0; i < tn; i++) {
        tp_t *q = &tp[i];
        int const X = x + q->x, Y = y + q->y, deep = q->set >> 4;
        ink = deep && !one ? by_depth[deep - 1] : color;
        switch(q->kind) {
        case TP_LETTER: case TP_FAT:
            /* (a line that goes on past the edge: whole letters only, and none that starts under the arrow) */
            if(typed && m2_whole_chars && (X < clip->x0 + 2 || X + 40 > clip->x1 || X > m2_last_start + FR_X)) {
                tx_glyph_t g;
                bool const small = (q->set & TP_SET) != set_of(SD);
                ask(q->set & TP_SET, q->id, &g);
                if(X + g.x < clip->x0 - 2 || X + g.x + g.w - 1 > clip->x1 || (!small && X > m2_last_start + FR_X)) break;
            }
            sets[deep] |= 1u << (q->set & TP_SET);
            break;
        case TP_RULE:
            fill(X, Y, q->w, q->h);
            if(bold && q->h == 1) for(int k = 0; k < q->w; k++) dot(X + k, Y - 1, 18);
            if(bold && q->w == 1) for(int k = 0; k < q->h; k++) dot(X + 1, Y + k, 18);
            break;
        case TP_ROOT: {
            int const f = bold ? 150 : 0, w = q->w << 8, x8 = X << 8, y8 = Y << 8, h = q->h << 8, em = em_px[q->set & TP_SET];
            stroke(x8 + w * 23 / 100, y8 + h - em * 256 * 47 / 100, x8 + w * 6 / 100, y8 + h - em * 256 * 37 / 100, 200 + f);
            stroke(x8 + w * 24 / 100, y8 + h - em * 256 * 47 / 100, x8 + w * 48 / 100, y8 + h, em * 21 + f);
            stroke(x8 + w - 100, y8, x8 + w * 50 / 100, y8 + h, em * 5 + 170 + f);
            break; }
        case TP_OTHER: case TP_SMALLOTHER: {
            char const one[3] = { (char)(q->id < 0x100 ? q->id : q->id >> 8), (char)(q->id < 0x100 ? 0 : q->id), 0 };
            if(Y - 12 < clip->y0 || Y + 4 > clip->y1) break;
            if(q->kind == TP_OTHER) rt_text(X, Y - rt_base(), color, one, bold);
            else rt_label(X, Y - 12, color, one, bold);
            break; }
        case TP_CASIO: m2_char(X - FR_X, Y - FR_Y, q->id, q->w, color); break;
        case TP_BOX: fill(X, Y, q->w, 1); fill(X, Y + q->h - 1, q->w, 1); fill(X, Y, 1, q->h); fill(X + q->w - 1, Y, 1, q->h); break;
        case TP_HERE: case TP_LIT: case TP_LITBOX: break;
        default: curved(q, X, Y, bold);
        }
    }
    for(int deep = 0; deep < 6; deep++) for(int k = E15; k <= E28; k++)
        if(sets[deep] >> k & 1) letters(k | deep << 4, x, y, deep && !one ? by_depth[deep - 1] : color, clip, bold);
}
bool tex_draw(expr_t const *e, int size, int x, int L, uint16_t color, tclip_t const *clip, bool bold, cursor_t const *c, tex_here_t *at)
{
    OPEN_PART();
    if(typed) {
        cur_ = c && c->e ? c : NULL;
        coloured = c && !e->parent;
        lit_ = c ? m2_sel_e : NULL;
        lit_a = m2_sel_a < m2_sel_b ? m2_sel_a : m2_sel_b;
        lit_b = m2_sel_a < m2_sel_b ? m2_sel_b : m2_sel_a;
        if(lit_a == lit_b) lit_ = NULL;
    }
    all(e, size);
    if(typed) { cur_ = NULL; lit_ = NULL; coloured = false; }
    if(bad) return false;
    int const y = L + (e->small ? TEX_BASE_SMALL : TEX_BASE);
    int lx[2] = { -1, -1 }, ly0 = 0, ly1 = 0;
    static tex_here_t none;
    if(!at) at = &none;
    at->found = at->lit = false;
    if(typed) for(int i = 0; i < tn; i++) {
        tp_t const *q = &tp[i];
        if(q->kind == TP_HERE) { at->found = true; at->x = x + q->x; at->y0 = y + q->y; at->y1 = y + q->y + q->h - 1; at->wide = q->id; at->small = q->w; }
        else if(q->kind == TP_LIT) lx[q->id] = x + q->x;
        else if(q->kind == TP_LITBOX) { ly0 = y + q->y; ly1 = ly0 + q->h; }
    }
    if(clip->y1 < clip->y0 || clip->x1 < clip->x0) return true;            /* (only where the cursor would be) */
    put_out(x, y, color, clip, bold, false);
    if(lx[0] >= 0 && lx[1] > lx[0]) {                    /* CLIP: white on black */
        tclip_t k = { (int16_t)(lx[0] > clip->x0 ? lx[0] : clip->x0), (int16_t)(ly0 > clip->y0 ? ly0 : clip->y0), (int16_t)(lx[1] - 1 < clip->x1 ? lx[1] - 1 : clip->x1), (int16_t)(ly1 < clip->y1 ? ly1 : clip->y1) };
        if(k.x0 <= k.x1 && k.y0 <= k.y1) {
            cl_ = &k; ink = OS_BLACK;
            fill(k.x0, k.y0, k.x1 - k.x0 + 1, k.y1 - k.y0 + 1);
            put_out(x, y, OS_WHITE, &k, bold, true);
            at->lit = true; at->lx0 = k.x0; at->ly0 = k.y0; at->lx1 = k.x1; at->ly1 = k.y1;
        }
    }
    return true;
}
