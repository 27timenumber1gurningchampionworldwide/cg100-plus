/* V210FORMS: SIM_APP=forms: the calls of src/formio.h from a script on stdin, one a line, its words apart by tabs ("\n" and "\t" in a value
   are written so). Everything comes out on stderr. tests/v210formstest.py uses it, and it is a way to try a form by hand:
     printf 'open\t0\t5\t0\nfields\nset\t0\t2.5\nsolve\ndump\n' | SIM_APP=forms cgos/sim/build/sim
   list E | open E N HOW | fields | set I TEXT | unit I NAME | get I | fill SEED | solve | dump | close | show E N KEYS... | parse TEXT | echo TEXT | time */
#include "formio.h"
#include <time.h>
static void forms_esc(char const *t) { for(; *t; t++) if(*t == '\n') fputs("\\n", stderr); else if(*t == '\t') fputs("\\t", stderr); else fputc(*t, stderr); }
static void forms_run(void)
{
    static char l[4096];
    while(fgets(l, sizeof l, stdin)) {
        char *w[64], *p = l;
        int n = 0;
        l[strcspn(l, "\n")] = 0;
        while(n < 63) { w[n++] = p; p = strchr(p, '\t'); if(!p) break; *p++ = 0; }
        for(int i = n; i < 64; i++) w[i] = "";
        for(int i = 1; i < n; i++) {
            char *o = w[i];
            for(char const *s = o; *s; s++) { if(*s == '\\' && (s[1] == 'n' || s[1] == 't')) *o++ = *++s == 'n' ? '\n' : '\t'; else *o++ = *s; }
            *o = 0;
        }
        int const a = atoi(w[1]), b = atoi(w[2]);
        bool ok = true;
        if(!strcmp(w[0], "echo")) fprintf(stderr, "%s\n", w[1]);
        else if(!strcmp(w[0], "time")) fprintf(stderr, "TIME %.3f\n", clock() * 1e3 / CLOCKS_PER_SEC);
        else if(!strcmp(w[0], "list")) for(int i = 0; i < fio_count(a); i++) { char t[80]; if(fio_title(FIO_ID(a, i), t, sizeof t)) fprintf(stderr, "FORM\t%d\t%d\t%s\n", a, i, t); }
        else if(!strcmp(w[0], "open")) ok = fio_open(FIO_ID(a, b), atoi(w[3]));
        else if(!strcmp(w[0], "close")) fio_close();
        else if(!strcmp(w[0], "set")) ok = fio_set(a, w[2]);
        else if(!strcmp(w[0], "fill")) ok = fio_fill_usual((uint32_t)a);
        else if(!strcmp(w[0], "unit")) {
            fio_field_t f;
            char u[32];
            ok = false;
            if(fio_field(a, &f)) for(int k = 0; k < f.units && !ok; k++) if(fio_unit(a, k, u, sizeof u) && !strcmp(u, w[2])) ok = fio_set_unit(a, k);
            if(!ok && fio_field(a, &f)) ok = !strcmp(f.unit, w[2]);
        }
        else if(!strcmp(w[0], "get")) { char t[2000]; ok = fio_get(a, t, sizeof t); fprintf(stderr, "GET\t%d\t", a); forms_esc(t); fputc('\n', stderr); }
        else if(!strcmp(w[0], "fields")) for(int i = 0; i < fio_fields(); i++) {
            fio_field_t f;
            char t[2000];
            fio_field(i, &f);
            fio_get(i, t, sizeof t);
            fprintf(stderr, "FIELD\t%d\t%d\t%s\t%s\t%s%s%s\t%g\t%g\t%dx%d\t%s\t", i, f.kind, f.name, f.unit, f.shown ? "s" : "-", f.needed ? "n" : "-", f.filled ? "f" : "-", f.lo, f.hi, f.rows, f.cols, f.hint);
            forms_esc(t);
            fputc('\t', stderr);
            for(int k = 0; k < f.options; k++) { fio_option(i, k, t, sizeof t); fprintf(stderr, "%s%s", k ? "|" : "", t); }
            fputc('\t', stderr);
            for(int k = 0; k < f.units; k++) { fio_unit(i, k, t, sizeof t); fprintf(stderr, "%s%s", k ? "|" : "", t); }
            fputc('\n', stderr);
        }
        else if(!strcmp(w[0], "solve")) { ok = fio_solve(); fprintf(stderr, "SOLVE\t%d\n", ok); }
        else if(!strcmp(w[0], "dump")) {
            char t[600];
            fio_answer_t s;
            fio_line_t v;
            for(int i = 0; fio_answer(i, &s); i++) { t[0] = 0; if(s.e) m2_to_ascii(s.e, t, sizeof t); fprintf(stderr, "ANS\t%d\t%s\t%s\t%s\t%.12g\t%s\n", i, s.name, s.text, s.unit, s.v, t); }
            for(int i = 0; fio_line(i, &v); i++) fprintf(stderr, "LINE\t%d\t%d\t%s\n", i, v.kind, v.text);
        }
        else if(!strcmp(w[0], "show")) {
            static char ks[1000];
            static char *k[200];
            fio_close();                    /* (the text of the keys outlives this line's) */
            snprintf(ks, sizeof ks, "%s", w[3]);
            nkeys = ki = 0;
            for(char *q = strtok(ks, " "); q && nkeys < 200; q = strtok(NULL, " ")) k[nkeys++] = q;
            keys = k;
            fprintf(stderr, "SHOWN\t%d\t%d\n", fio_show(FIO_ID(a, b)), nkeys - ki);
        }
        else if(!strcmp(w[0], "parse")) { char t[600] = "?"; expr_t *e = fio_expr(w[1]); if(e) m2_to_ascii(e, t, sizeof t); fprintf(stderr, "PARSE\t%s\n", t); m2_free(e); }
        else { fprintf(stderr, "?? %s\n", w[0]); exit(2); }
        if(!ok) fprintf(stderr, "ERR\t%s\t%s\t%s\t%d\t%s\n", fio_err[0], fio_err[1], fio_err[2], fio_err_field, w[0]);
    }
    exit(0);
}
