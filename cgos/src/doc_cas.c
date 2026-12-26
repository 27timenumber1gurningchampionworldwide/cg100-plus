/* V210DOC: doc_cas.h by CG100+'s own symbolic maths (cas.h): what Calculate answers with its commands */
#include "doc_cas.h"
#include "cas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII 1600
static char line[ASCII], cmd[ASCII + 200];

bool dcas_begin(char *why)
{
    if(cas_here()) return true;
    snprintf(why, 72, "Needs A-level Maths (CGMATHS.CGP)");
    return false;
}
bool dcas_assume(expr_t const *e, char *why) { (void)e; snprintf(why, 72, "This engine can't assume anything"); return false; }

int dcas_call(expr_t const *e, int i, bool *letters)
{
    static char const *const names[] = { "diff(", "integrate(", "solve(", "limit(", "series(", "partfrac(", "subst(", "factor(", "expand(", "coeff(" };
    if(i >= e->n || e->it[i].kind != IT_CHAR || e->it[i].code < TOK_BASE) return 0;
    char const *t = m2_token_text(e->it[i].code);
    int n = t ? (int)strlen(t) : 0;
    if(!n || t[n - 1] != '(') return 0;
    *letters = false;
    for(unsigned k = 0; k < sizeof names / sizeof *names; k++) if(!strcmp(t, names[k])) *letters = true;
    return 1;
}

static bool relation(expr_t const *e)
{
    for(int i = 0; i < e->n; i++) if(e->it[i].kind == IT_CHAR) {
        int c = e->it[i].code;
        if(c == '=' || c == '<' || c == '>' || (c >= 0x10 && c <= 0x12)) return true;
    }
    return false;
}

bool dcas_work(expr_t const *e, int letter, expr_t const *from, expr_t const *to, dcas_out_t *o)
{
    memset(o, 0, sizeof *o);
    for(int i = 0; i < e->n; i++) if(e->it[i].kind == IT_GRID) { snprintf(o->why, sizeof o->why, "A matrix can't be used here"); return false; }
    m2_to_ascii(e, line, sizeof line);
    if(m2_ascii_cut || strlen(line) > 230) { snprintf(o->why, sizeof o->why, "Too long with everything put in"); return false; }
    if(letter >= 0) {
        char v[8] = { letter == 26 ? 'x' : (char)('A' + letter) };
        if(letter == 27) strcpy(v, "theta");
        if(from && to) {
            static char a[80], b[80];
            m2_to_ascii(from, a, sizeof a);
            bool cut = m2_ascii_cut;
            m2_to_ascii(to, b, sizeof b);
            if(cut || m2_ascii_cut) { snprintf(o->why, sizeof o->why, "Too long with everything put in"); return false; }
            snprintf(cmd, sizeof cmd, "trigsolve(%s,%s,%s,%s)", line, v, a, b);
        }
        else snprintf(cmd, sizeof cmd, "solve(%s,%s)", line, v);
    }
    else if(cas_is_command(line)) strcpy(cmd, line);
    else snprintf(cmd, sizeof cmd, relation(e) ? "solve(%s)" : "simplify(%s)", line);
    expr_t *out = m2_new(NULL, 0, false);
    if(!out) { snprintf(o->why, sizeof o->why, "Not enough memory"); return false; }
    int code = 0;
    bool keep = cas_keep_ans;
    cas_keep_ans = true;
    ev_reason = NULL;
    bool ok = cas_line(cmd, out, &code) && !code;
    cas_keep_ans = keep;
    for(int k = 0; cas_work_rows && k < cas_work_nrows; k++) m2_free(cas_work_rows[k]);      /* (the Working is Calculate's) */
    free(cas_work_rows);
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    if(!ok) {
        snprintf(o->why, sizeof o->why, "%s", ev_reason && code != EV_SYNTAX ? ev_reason : letter >= 0 ? "Can't solve this one" : code == EV_SYNTAX ? "Can't read this formula" : "Can't work this one out");
        for(char *c = o->why; *c; c++) if(*c == '\n') *c = ' ';
        m2_free(out);
        return false;
    }
    snprintf(o->note, sizeof o->note, "%s", cas_note);
    if(letter >= 0 && cas_last) {           /* each solution by itself */
        cx a = cas_last;
        bool list = c_type(a) == C_LIST, plain = true;
        int m = list ? c_n(a) : 1;
        #define VALUE(k) ({ cx r_ = list ? c_arg(a, k) : a; c_type(r_) == C_REL && c_kind(r_) == R_EQ ? c_arg(r_, 1) : r_; })
        for(int k = 0; k < m; k++) {
            int t = c_type(VALUE(k));
            if(t == C_REL || t == C_LIST) plain = false;
        }
        if(plain) {
            m2_free(out);
            for(int k = 0; k < m; k++) {
                if(o->n == DOC_ROOTS) { o->more = true; break; }
                if((o->show[o->n] = m2_new(NULL, 0, false))) cas_show(VALUE(k), o->show[o->n++]);
            }
            if(!m) snprintf(o->why, sizeof o->why, "No solution");
            return m > 0;
        }
    }
    if(letter >= 0) { m2_free(out); snprintf(o->why, sizeof o->why, cas_last ? "Can't solve this one" : "No solution"); return false; }
    o->show[0] = out;
    o->n = 1;
    return true;
}
