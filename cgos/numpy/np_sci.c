/* CG100+ (V210NUMPY): the few of scipy that scripts from a course use: optimize (newton, bisect, brentq, fsolve, minimize_scalar) and
   integrate (quad, odeint, trapezoid, simpson) (np.h) */
#include "np.h"
#define D(a) ((double *)(a)->p)

/* the script's f(x, *args) */
typedef struct { mp_obj_t f, *v; int n; } fun_t;
static fun_t fun(mp_obj_t f, mp_obj_t args)
{
    size_t n = 0;
    mp_obj_t *v = NULL;
    if(GIVEN(args)) { if(mp_obj_is_type(args, &mp_type_tuple) || mp_obj_is_type(args, &mp_type_list)) mp_obj_get_array(args, &n, &v); else { v = &args; n = 1; } }
    fun_t t = { f, m_new(mp_obj_t, n + 2), (int)n };
    if(n) memcpy(t.v + 1, v, n * sizeof *v);
    return t;
}
static mp_obj_t call(fun_t *f, mp_obj_t x) { mpy129_work(1); f->v[0] = x; return mp_call_function_n_kw(f->f, 1 + f->n, 0, f->v); }
static double at(fun_t *f, double x) { return np_f64(call(f, mp_obj_new_float(x))); }
static void warn(char const *kind, char const *s) { mp_printf(&mp_plat_print, "%s: %s\n", kind, s); }

//--- one unknown ----------------------------------------------------------------------------------------------

NPF(newton, NPQ(newton), 2, NPQ(func), NPQ(x0), NPQ(fprime), NPQ(args), NPQ(tol), NPQ(maxiter), NPQ(x1))
{
    fun_t f = fun(a[0], a[3]), g = GIVEN(a[2]) ? fun(a[2], a[3]) : f;
    double x = np_f64(a[1]), tol = GIVEN(a[4]) ? np_f64(a[4]) : 1.48e-8, x1 = 0;
    int most = GIVEN(a[5]) ? mp_obj_get_int(a[5]) : 50;
    char t[140];
    if(tol <= 0) VALUE("tol too small (%g <= 0)", tol);
    if(GIVEN(a[2])) {
        for(int i = 0; i < most; i++) {
            double y = at(&f, x), d;
            if(y == 0) return mp_obj_new_float(x);
            d = at(&g, x);
            if(d == 0) { snprintf(t, sizeof t, "Derivative was zero. Failed to converge after %d iterations, value is %.15g.", i + 1, x); mp_raise_msg_varg(&mp_type_RuntimeError, MP_ERROR_TEXT("%s"), t); }
            x1 = x - y / d;
            if(fabs(x1 - x) <= tol) return mp_obj_new_float(x1);
            x = x1;
        }
    }
    else {          /* the secant's */
        double p = x, q = GIVEN(a[6]) ? np_f64(a[6]) : x * (1 + 1e-4) + (x >= 0 ? 1e-4 : -1e-4), u = at(&f, p), v = at(&f, q);
        if(fabs(v) < fabs(u)) { double s = p; p = q; q = s; s = u; u = v; v = s; }
        for(int i = 0; i < most; i++) {
            if(v == u) {
                if(q != p) { snprintf(t, sizeof t, "Tolerance of %.10g reached. Failed to converge after %d iterations, value is %.15g.", q - p, i + 1, q); mp_raise_msg_varg(&mp_type_RuntimeError, MP_ERROR_TEXT("%s"), t); }
                return mp_obj_new_float((p + q) / 2);
            }
            x1 = fabs(v) > fabs(u) ? (-u / v * q + p) / (1 - u / v) : (-v / u * p + q) / (1 - v / u);
            if(fabs(x1 - q) <= tol) return mp_obj_new_float(x1);
            p = q; u = v;
            q = x1; v = at(&f, q);
        }
    }
    snprintf(t, sizeof t, "Failed to converge after %d iterations, value is %.15g.", most, x1);
    mp_raise_msg_varg(&mp_type_RuntimeError, MP_ERROR_TEXT("%s"), t);
}
static mp_obj_t between(mp_obj_t *a, bool fast)
{
    fun_t f = fun(a[0], a[3]);
    double p = np_f64(a[1]), q = np_f64(a[2]), u = at(&f, p), v = at(&f, q), xtol = GIVEN(a[4]) ? np_f64(a[4]) : 2e-12, rtol = 8.881784197001252e-16;
    int most = GIVEN(a[5]) ? mp_obj_get_int(a[5]) : 100;
    if(u == 0) return mp_obj_new_float(p);
    if(v == 0) return mp_obj_new_float(q);
    if(!((u < 0) != (v < 0))) VALUE("f(a) and f(b) must have different signs");
    if(!fast) {
        double d = q - p;
        for(int i = 0; i < most; i++) {
            d *= 0.5;
            double m = p + d, w = at(&f, m);
            if((w < 0) == (u < 0)) p = m;
            if(w == 0 || fabs(d) < xtol + rtol * fabs(m)) return mp_obj_new_float(m);
        }
    }
    else {          /* Brent's */
        double c = p, w = u, d = q - p, e = d;
        for(int i = 0; i < most; i++) {
            if((v < 0) == (w < 0)) { c = p; w = u; d = e = q - p; }
            if(fabs(w) < fabs(v)) { p = q; q = c; c = p; u = v; v = w; w = u; }
            double tol = (xtol + rtol * fabs(q)) / 2, m = (c - q) / 2;
            if(v == 0 || fabs(m) < tol) return mp_obj_new_float(q);
            if(fabs(e) >= tol && fabs(u) > fabs(v)) {
                double s = v / u, x, y;
                if(p == c) { x = 2 * m * s; y = 1 - s; }
                else { double r = v / w, z = u / w; x = s * (2 * m * z * (z - r) - (q - p) * (r - 1)); y = (z - 1) * (r - 1) * (s - 1); }
                if(x > 0) y = -y; else x = -x;
                double lim = 3 * m * y - fabs(tol * y);
                if(2 * x < (lim < fabs(e * y) ? lim : fabs(e * y))) { e = d; d = x / y; } else d = e = m;
            }
            else d = e = m;
            p = q; u = v;
            q += fabs(d) > tol ? d : m > 0 ? tol : -tol;
            v = at(&f, q);
        }
    }
    mp_raise_msg_varg(&mp_type_RuntimeError, MP_ERROR_TEXT("Failed to converge after %d iterations."), most);
}
NPF(bisect, NPQ(bisect), 3, NPQ(f), NPQ(a), NPQ(b), NPQ(args), NPQ(xtol), NPQ(maxiter)) { return between(a, false); }
NPF(brentq, NPQ(brentq), 3, NPQ(f), NPQ(a), NPQ(b), NPQ(args), NPQ(xtol), NPQ(maxiter)) { return between(a, true); }

//--- as many equations as unknowns --------------------------------------------------------------------------------------

static double length(double const *v, int n) { double s = 0; for(int i = 0; i < n; i++) s = hypot(s, v[i]); return s; }
static void values(fun_t *f, arr_t *x, bool scalar, double *out)
{
    arr_t *y = np_flat(np_array(call(f, scalar ? OBJ(np_copy_as(x, -1)) : OBJ(np_copy_as(x, -1))), -1), T_F64);
    if(y->n != x->n) TYPE("fsolve: there is a mismatch between the input and output shape of the 'func' argument: %d unknowns, %d equations", x->n, y->n);
    memcpy(out, y->p, y->n * 8);
}
NPF(fsolve, NPQ(fsolve), 2, NPQ(func), NPQ(x0), NPQ(args), NPQ(fprime), NPQ(full_output), NPQ(xtol))
{
    fun_t f = fun(a[0], a[2]);
    arr_t *x = np_copy_as(np_array(a[1], -1), T_F64);
    bool scalar = !x->nd;
    double tol = GIVEN(a[5]) ? np_f64(a[5]) : 1.49012e-8;
    x = np_reshape(x, 1, (int[]){ x->n });
    int n = x->n, *perm = m_new(int, n + 1), sign;
    double *y = m_new(double, n + 1), *z = m_new(double, n + 1), *j = m_new(double, n * n + 1), *d = m_new(double, n + 1);
    arr_t *t = np_copy_as(x, -1);
    values(&f, x, scalar, y);
    bool ok = false;
    for(int round = 0; round < 200 && !ok; round++) {
        double was = length(y, n);
        if(was == 0) { ok = true; break; }
        if(!isfinite(was)) break;
        for(int c = 0; c < n; c++) {            /* each slope from a step to the side */
            memcpy(t->p, x->p, n * 8);
            double h = 1.4901161193847656e-08 * (fabs(D(x)[c]) > 0 ? fabs(D(x)[c]) : 1);
            D(t)[c] += h;
            values(&f, t, scalar, z);
            for(int r = 0; r < n; r++) j[r * n + c] = (z[r] - y[r]) / h;
        }
        if(!np_lu(j, n, perm, &sign)) {
            /* flat here: a little further on it may not be */
            for(int c = 0; c < n; c++) D(x)[c] += 1e-3 * (1 + fabs(D(x)[c])) * (1 + 0.1 * c);
            values(&f, x, scalar, y);
            continue;
        }
        memcpy(d, y, n * 8);
        np_lu_solve(j, n, perm, d, 1);
        double step = 1, len = length(d, n), now = was;
        for(int k = 0; k < 30; k++, step /= 2) {        /* the whole step, or less of it while it does not get nearer */
            for(int c = 0; c < n; c++) D(t)[c] = D(x)[c] - step * d[c];
            values(&f, t, scalar, z);
            now = length(z, n);
            if(now < was || step * len <= tol * 1e-3 * (1 + length(D(x), n))) break;
        }
        if(now <= was) { memcpy(x->p, t->p, n * 8); memcpy(y, z, n * 8); }
        double size = length(D(x), n);
        if(step == 1 && len <= tol * size) ok = true;
        if(len <= 1e-15 && size <= 1e-8) ok = true;
        if(now >= was) { ok = len <= 1e-6 * (size + 1e-6) || was <= 1e-12; break; }
    }
    if(!ok && length(y, n) > 1e-10 * (1 + length(D(x), n))) warn("RuntimeWarning", "The iteration is not making good progress, as measured by the improvement from the last ten iterations.");
    else ok = true;
    if(YES(a[4], false)) return np_tuple(4, OBJ(x), mp_obj_new_dict(0), MP_OBJ_NEW_SMALL_INT(ok ? 1 : 5), mp_obj_new_str(ok ? "The solution converged." : "The iteration is not making good progress.", ok ? 23 : 42));
    return OBJ(x);
}

//--- the least value ------------------------------------------------------------------------------------------------------

static qstr const min_names[] = { MP_QSTR_x, MP_QSTR_fun, MP_QSTR_nfev, MP_QSTR_success };
NPF(minimize_scalar, NPQ(minimize_scalar), 1, NPQ(fun), NPQ(bracket), NPQ(bounds), NPQ(args), NPQ(method), NPQ(tol))
{
    fun_t f = fun(a[0], a[3]);
    double lo, hi, x, fx, tol = GIVEN(a[5]) ? np_f64(a[5]) : 1.48e-8;
    int n = 0;
    double const gold = 0.3819660112501051;
    if(GIVEN(a[2])) {
        arr_t *b = np_flat(np_array(a[2], -1), T_F64);
        if(b->n != 2) VALUE("bounds must have two elements");
        lo = D(b)[0]; hi = D(b)[1];
        if(lo > hi) VALUE("The lower bound exceeds the upper bound.");
        if(!GIVEN(a[5])) tol = 1e-9;
        x = lo + gold * (hi - lo);
        fx = at(&f, x); n++;
    }
    else {          /* downhill in growing steps, until it goes up again */
        double p = 0, q = 1;
        if(GIVEN(a[1])) { arr_t *b = np_flat(np_array(a[1], -1), T_F64); if(b->n < 2) VALUE("bracketing interval must be length 2 or 3 sequence"); p = D(b)[0]; q = D(b)[b->n == 3 ? 1 : 1]; }
        double u = at(&f, p), v = at(&f, q), w, r;
        if(u < v) { r = p; p = q; q = r; r = u; u = v; v = r; }
        r = q + 1.618034 * (q - p); w = at(&f, r); n = 3;
        while(w < v) {
            if(n++ > 300 || !isfinite(r)) mp_raise_msg(&mp_type_RuntimeError, MP_ERROR_TEXT("The algorithm terminated without finding a valid bracket. Consider trying different initial points."));
            double s = r + 1.618034 * (r - q);
            p = q; q = r; v = w; r = s; w = at(&f, r);
        }
        lo = p < r ? p : r; hi = p < r ? r : p; x = q; fx = v;
    }
    double w = x, v = x, fw = fx, fv = fx, d = 0, e = 0;
    bool ok = false;
    for(int i = 0; i < 500; i++) {
        double m = (lo + hi) / 2, t1 = tol * fabs(x) + 1e-11, t2 = 2 * t1;
        if(fabs(x - m) <= t2 - (hi - lo) / 2) { ok = true; break; }
        bool cut = true;
        if(fabs(e) > t1) {                      /* the parabola through the three */
            double r = (x - w) * (fx - fv), q = (x - v) * (fx - fw), p = (x - v) * q - (x - w) * r;
            q = 2 * (q - r);
            if(q > 0) p = -p;
            q = fabs(q);
            double was = e;
            e = d;
            if(fabs(p) < fabs(q * was / 2) && p > q * (lo - x) && p < q * (hi - x)) {
                d = p / q;
                double u = x + d;
                if(u - lo < t2 || hi - u < t2) d = m > x ? t1 : -t1;
                cut = false;
            }
        }
        if(cut) { e = x >= m ? lo - x : hi - x; d = gold * e; }
        double u = fabs(d) >= t1 ? x + d : x + (d > 0 ? t1 : -t1), fu = at(&f, u);
        n++;
        if(fu <= fx) { if(u >= x) lo = x; else hi = x; v = w; fv = fw; w = x; fw = fx; x = u; fx = fu; }
        else {
            if(u < x) lo = u; else hi = u;
            if(fu <= fw || w == x) { v = w; fv = fw; w = u; fw = fu; }
            else if(fu <= fv || v == x || v == w) { v = u; fv = fu; }
        }
    }
    mp_obj_t r[4] = { mp_obj_new_float(x), mp_obj_new_float(fx), MP_OBJ_NEW_SMALL_INT(n), mp_obj_new_bool(ok && isfinite(fx)) };
    return mp_obj_new_attrtuple(min_names, 4, r);
}

//--- integrals ---------------------------------------------------------------------------------------------------------------

/* Gauss and Kronrod's 21 points */
static double const xk[11] = { 0.995657163025808080735527280689003, 0.973906528517171720077964012084452, 0.930157491355708226001207180059508, 0.865063366688984510732096688423493,
    0.780817726586416897063717578345042, 0.679409568299024406234327365114874, 0.562757134668604683339000099272694, 0.433395394129247190799265943165784,
    0.294392862701460198131126603103866, 0.14887433898163121088482600112972, 0 };
static double const wk[11] = { 0.011694638867371874278064396062192, 0.03255816230796472747881897245939, 0.05475589657435199603138130024458, 0.07503967481091995276704314091619,
    0.093125454583697605535065465083366, 0.109387158802297641899210590325805, 0.123491976262065851077958109585166, 0.134709217311473325928054001771707,
    0.142775938577060080797094273138717, 0.147739104901338491374841515972068, 0.149445554002916905664936468389821 };
static double const wg[5] = { 0.066671344308688137593568809893332, 0.149451349150580593145871339657776, 0.219086362515982043995534934228163, 0.269266719309996355091226921569469, 0.295524224714752870173815619188769 };
/* mode: 0 from a to b; else x = end + dir (1 - t) / t for t from 0 to 1 (and 2: both ways at once) */
typedef struct { fun_t f; int mode; double end, dir; } integ_t;
static double qf(integ_t *q, double t)
{
    if(!q->mode) return at(&q->f, t);
    double s = (1 - t) / t, y = at(&q->f, q->end + q->dir * s);
    if(q->mode == 2) y += at(&q->f, -s);
    return y / (t * t);
}
static double panel(integ_t *q, double a, double b, double *err)
{
    double c = (a + b) / 2, h = (b - a) / 2, y = qf(q, c), k = y * wk[10], g = 0, all = fabs(k), v[21];
    v[20] = y;
    for(int i = 0; i < 10; i++) {
        double u = v[2 * i] = qf(q, c - h * xk[i]), w = v[2 * i + 1] = qf(q, c + h * xk[i]);
        k += wk[i] * (u + w);
        all += wk[i] * (fabs(u) + fabs(w));
        if(i & 1) g += wg[i / 2] * (u + w);
    }
    double mean = k / 2, var = wk[10] * fabs(y - mean);
    for(int i = 0; i < 10; i++) var += wk[i] * (fabs(v[2 * i] - mean) + fabs(v[2 * i + 1] - mean));
    k *= h; var *= fabs(h); all *= fabs(h);
    double e = fabs(k - g * h);
    if(var != 0 && e != 0) { double r = pow(200 * e / var, 1.5); e = var * (r < 1 ? r : 1); }
    if(all > 1e-290 && e < 1.1e-14 * all) e = 1.1e-14 * all;
    *err = e;
    return k;
}
NPF(quad, NPQ(quad), 3, NPQ(func), NPQ(a), NPQ(b), NPQ(args), NPQ(full_output), NPQ(epsabs), NPQ(epsrel), NPQ(limit))
{
    integ_t q = { .f = fun(a[0], a[3]) };
    double lo = np_f64(a[1]), hi = np_f64(a[2]), sign = 1, ea = GIVEN(a[5]) ? np_f64(a[5]) : 1.49e-8, er = GIVEN(a[6]) ? np_f64(a[6]) : 1.49e-8;
    if(isnan(lo) || isnan(hi)) VALUE("quad: the limits must be numbers");
    if(lo == hi) return np_tuple(2, mp_obj_new_float(0), mp_obj_new_float(0));
    if(lo > hi) { double t = lo; lo = hi; hi = t; sign = -1; }
    if(isinf(lo) && isinf(hi)) { q.mode = 2; q.dir = 1; }
    else if(isinf(hi)) { q.mode = 1; q.end = lo; q.dir = 1; }
    else if(isinf(lo)) { q.mode = 1; q.end = hi; q.dir = -1; }
    if(q.mode) { lo = 0; hi = 1; }
    enum { MOST = 160 };
    typedef struct { double a, b, v, e; } part_t_;
    part_t_ *p = m_new(part_t_, MOST);
    int n = 1;
    p[0] = (part_t_){ lo, hi };
    p[0].v = panel(&q, lo, hi, &p[0].e);
    double v = p[0].v, e = p[0].e;
    bool bad = false;
    while(e > ea && e > er * fabs(v)) {
        int w = 0;
        for(int i = 1; i < n; i++) if(p[i].e > p[w].e) w = i;
        double m = (p[w].a + p[w].b) / 2;
        if(n == MOST || !(fabs(p[w].b - p[w].a) > 1e-15 * (fabs(m) + 1e-280)) || !isfinite(v)) { bad = true; break; }
        p[n].a = m; p[n].b = p[w].b; p[w].b = m;
        p[w].v = panel(&q, p[w].a, m, &p[w].e);
        p[n].v = panel(&q, m, p[n].b, &p[n].e);
        n++;
        v = e = 0;
        for(int i = 0; i < n; i++) { v += p[i].v; e += p[i].e; }
    }
    if(bad || !isfinite(v)) {
        if(!isfinite(v) || e > 1e-6 * (1 + fabs(v))) warn("IntegrationWarning", "The integral is probably divergent, or slowly convergent.");
    }
    return np_tuple(2, mp_obj_new_float(sign * v), mp_obj_new_float(e));
}
NPF(simpson, NPQ(simpson), 1, NPQ(y), NPQ(x), NPQ(dx))
{
    arr_t *y = np_flat(np_array(a[0], -1), T_F64), *x = GIVEN(a[1]) ? np_flat(np_array(a[1], -1), T_F64) : NULL;
    int n = y->n;
    double h = GIVEN(a[2]) ? np_f64(a[2]) : 1, s = 0;
    if(y->nd != 1 || (x && x->n != n)) VALUE("If given, length of x along axis must be the same as y.");
    #define X(i) (x ? D(x)[i] : (i) * h)
    if(n == 2) return mp_obj_new_float((X(1) - X(0)) * (D(y)[0] + D(y)[1]) / 2);
    int i = 0;
    for(; i + 2 < n; i += 2) {
        double g = X(i + 1) - X(i), k = X(i + 2) - X(i + 1), t = g + k;
        s += t / 6 * (D(y)[i] * (2 - k / g) + D(y)[i + 1] * t * t / (g * k) + D(y)[i + 2] * (2 - g / k));
    }
    if(n > 2 && i == n - 2) {           /* an even number of points: the last strip from the parabola through the last three */
        double g = X(n - 2) - X(n - 3), k = X(n - 1) - X(n - 2);
        s += D(y)[n - 1] * (2 * k * k + 3 * g * k) / (6 * (g + k)) + D(y)[n - 2] * (k * k + 3 * k * g) / (6 * g) - D(y)[n - 3] * k * k * k / (6 * g * (g + k));
    }
    return mp_obj_new_float(s);
}

/* y' = f(y, t): Dormand and Prince's step of fifth order, as long as the error allows */
typedef struct { fun_t f; bool tfirst, scalar; int n; } ode_t;
static void slope(ode_t *o, double t, double const *y, double *out)
{
    arr_t *v = np_new1(T_F64, o->n);
    memcpy(v->p, y, o->n * 8);
    mp_obj_t q[2] = { OBJ(v), mp_obj_new_float(t) };
    mpy129_work(1);
    o->f.v[0] = q[o->tfirst];
    o->f.v[1] = q[!o->tfirst];
    arr_t *r = np_flat(np_array(mp_call_function_n_kw(o->f.f, 2 + o->f.n, 0, o->f.v), -1), T_F64);
    if(r->n != o->n) mp_raise_msg_varg(&mp_type_RuntimeError, MP_ERROR_TEXT("The size of the array returned by func (%d) does not match the size of y0 (%d)."), r->n, o->n);
    memcpy(out, r->p, o->n * 8);
}
NPF(odeint, NPQ(odeint), 3, NPQ(func), NPQ(y0), NPQ(t), NPQ(args), NPQ(tfirst), NPQ(rtol), NPQ(atol))
{
    static double const c[7] = { 0, 1 / 5.0, 3 / 10.0, 4 / 5.0, 8 / 9.0, 1, 1 };
    static double const b[7][6] = { { 0 }, { 1 / 5.0 }, { 3 / 40.0, 9 / 40.0 }, { 44 / 45.0, -56 / 15.0, 32 / 9.0 }, { 19372 / 6561.0, -25360 / 2187.0, 64448 / 6561.0, -212 / 729.0 },
        { 9017 / 3168.0, -355 / 33.0, 46732 / 5247.0, 49 / 176.0, -5103 / 18656.0 }, { 35 / 384.0, 0, 500 / 1113.0, 125 / 192.0, -2187 / 6784.0, 11 / 84.0 } };
    static double const er[7] = { 71 / 57600.0, 0, -71 / 16695.0, 71 / 1920.0, -17253 / 339200.0, 22 / 525.0, -1 / 40.0 };
    arr_t *y0 = np_flat(np_array(a[1], -1), T_F64), *ts = np_flat(np_array(a[2], -1), T_F64);
    if(y0->nd > 1) VALUE("Initial condition y0 must be one-dimensional.");
    /* (one place more than fun() made: the second of its two) */
    ode_t o = { fun(a[0], a[3]), YES(a[4], false), !y0->nd, y0->n };
    if(o.f.n) { mp_obj_t *v = m_new(mp_obj_t, o.f.n + 2); memcpy(v + 2, o.f.v + 1, o.f.n * sizeof *v); o.f.v = v; }
    int n = o.n, m = ts->n;
    double rtol = GIVEN(a[5]) ? np_f64(a[5]) : 1.49012e-8, atol = GIVEN(a[6]) ? np_f64(a[6]) : 1.49012e-8;
    arr_t *out = np_new2(T_F64, m, n);
    if(!m) return OBJ(out);
    double *y = m_new(double, 9 * n + 1), *z = y + n, *k = z + n, t = D(ts)[0], h = 0;
    memcpy(y, y0->p, n * 8);
    memcpy(out->p, y, n * 8);
    slope(&o, t, y, k);
    for(int i = 1; i < m; i++) {
        double to = D(ts)[i], dir = to >= t ? 1 : -1;
        int steps = 0;
        if(h == 0 || (h > 0) != (dir > 0)) {
            double s = 0, d = 0;
            for(int j = 0; j < n; j++) { double w = atol + rtol * fabs(y[j]); s = fmax(s, fabs(y[j]) / w); d = fmax(d, fabs(k[j]) / w); }
            h = dir * (d > 1e-5 && s > 1e-5 ? 0.01 * s / d : 1e-6);
            if(fabs(h) > fabs(to - t)) h = to - t;
        }
        while(t != to) {
            bool last = fabs(h) >= fabs(to - t) * 0.999999;
            double g = last ? to - t : h, e = 0;
            for(int s = 1; s < 7; s++) {
                for(int j = 0; j < n; j++) { double v = 0; for(int q = 0; q < s; q++) v += b[s][q] * k[q * n + j]; z[j] = y[j] + g * v; }
                slope(&o, t + c[s] * g, z, k + s * n);
            }
            for(int j = 0; j < n; j++) {
                double v = 0, w = atol + rtol * fmax(fabs(y[j]), fabs(z[j]));
                for(int s = 0; s < 7; s++) v += er[s] * k[s * n + j];
                v = fabs(g * v) / w;
                if(!(v <= e)) e = v;
            }
            if(++steps > 20000 || !(fabs(g) > 1e-15 * fabs(t)) || isnan(e)) {
                warn("ODEintWarning", "Excess work done on this call (perhaps wrong Dfun type).");
                for(int r = i; r < m; r++) for(int j = 0; j < n; j++) D(out)[r * n + j] = NAN;
                return OBJ(out);
            }
            double scale = e == 0 ? 5 : 0.9 * pow(e, -0.2);
            if(e <= 1) {
                t = last ? to : t + g;
                memcpy(y, z, n * 8);
                memcpy(k, k + 6 * n, n * 8);
                if(!last || scale < 1) h = g * (scale > 5 ? 5 : scale < 0.2 ? 0.2 : scale);
            }
            else h = g * (scale < 0.2 ? 0.2 : scale > 0.9 ? 0.9 : scale);
        }
        memcpy(D(out) + i * n, y, n * 8);
    }
    return OBJ(out);
}
