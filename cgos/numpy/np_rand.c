/* CG100+ (V210NUMPY): numpy.random: the Mersenne Twister, used as numpy uses it, so that np.random.seed(42) gives here the numbers it gives on
   a computer (rand, randint, uniform, normal, choice, shuffle, exponential ...; the Generator of default_rng() has the same source, not numpy's) */
#include "np.h"

#define N 624
static struct { uint32_t s[N]; int at; bool seeded, has; double kept; } rng;
#define D(a) ((double *)(a)->p)
#define I(a) ((i64 *)(a)->p)

static void seed(uint32_t s)
{
    for(int i = 0; i < N; i++) { rng.s[i] = s; s = 1812433253u * (s ^ (s >> 30)) + i + 1; }
    rng.at = N;
    rng.seeded = true;
    rng.has = false;
}
void np_rand_reset(void) { rng.seeded = false; }
static uint32_t next(void)
{
    if(!rng.seeded) seed((uint32_t)mpy129_seed());
    if(rng.at == N) {
        for(int i = 0; i < N; i++) {
            uint32_t y = (rng.s[i] & 0x80000000u) | (rng.s[(i + 1) % N] & 0x7fffffffu);
            rng.s[i] = rng.s[(i + 397) % N] ^ (y >> 1) ^ (y & 1 ? 0x9908b0dfu : 0);
        }
        rng.at = 0;
    }
    uint32_t y = rng.s[rng.at++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    return y ^ (y >> 18);
}
static double unit(void) { uint32_t a = next() >> 5, b = next() >> 6; return (a * 67108864.0 + b) / 9007199254740992.0; }
static double gauss(void)
{
    if(rng.has) { rng.has = false; return rng.kept; }
    double x, y, r;
    do { x = 2.0 * unit() - 1.0; y = 2.0 * unit() - 1.0; r = x * x + y * y; } while(r >= 1.0 || r == 0.0);
    double f = sqrt(-2.0 * log(r) / r);
    rng.kept = f * x;
    rng.has = true;
    return f * y;
}
/* 0 to max, each as likely */
static uint32_t upto(uint32_t max)
{
    uint32_t mask = max, v;
    if(!max) return 0;
    for(int s = 1; s < 32; s *= 2) mask |= mask >> s;
    while((v = next() & mask) > max) { }
    return v;
}
NPF(r_seed, NPQ(seed), 0, NPQ(seed))
{
    if(!GIVEN(a[0])) { rng.seeded = false; return mp_const_none; }
    i64 s = np_i64(a[0]);
    if(s < 0 || s > 0xffffffffLL) VALUE("Seed must be between 0 and 2**32 - 1");
    seed((uint32_t)s);
    return mp_const_none;
}

static double beside(double x)      /* ln gamma(x + 1), for the Poisson numbers */
{
    return lgamma(x + 1);
}
static int poisson(double lam)
{
    if(lam < 0 || isnan(lam)) VALUE("lam < 0 or lam is NaN");
    if(lam == 0) return 0;
    if(lam < 10) {
        double e = exp(-lam), p = 1;
        int k = 0;
        while(1) { p *= unit(); if(p > e) k++; else return k; }
    }
    double s = sqrt(lam), l = log(lam), b = 0.931 + 2.53 * s, a = -0.059 + 0.02483 * b, inv = 1.1239 + 1.1328 / (b - 3.4), vr = 0.9277 - 3.6224 / (b - 2);
    while(1) {
        double u = unit() - 0.5, v = unit(), us = 0.5 - fabs(u), k = floor((2 * a / us + b) * u + lam + 0.43);
        if(us >= 0.07 && v <= vr) return (int)k;
        if(k < 0 || (us < 0.013 && v > us)) continue;
        if(log(v) + log(inv) - log(a / (us * us) + b) <= -lam + k * l - beside(k)) return (int)k;
    }
}
static int binomial(int n, double p)
{
    if(n < 0) VALUE("n < 0");
    if(!(p >= 0 && p <= 1)) VALUE("p < 0, p > 1 or p is NaN");
    if(!n || p == 0) return 0;
    if(p > 0.5) return n - binomial(n, 1 - p);
    if(n * p > 30) { int k = 0; for(int i = 0; i < n; i++) k += unit() < p; np_tick(n * 4); return k; }     /* (numpy's own way for these is another) */
    double q = 1 - p, qn = exp(n * log(q)), np = n * p, top = np + 10.0 * sqrt(np * q + 1), bound = n < top ? n : floor(top);
    double x = 0, px = qn, u = unit();
    while(u > px) {
        x++;
        if(x > bound) { x = 0; px = qn; u = unit(); }
        else { u -= px; px = (n - x + 1) * p * px / (x * q); }
    }
    return (int)x;
}

/* size=...: none: one number */
enum { V_UNIT, V_UNIFORM, V_NORMAL, V_EXP, V_POISSON, V_BINOMIAL, V_INT };
static double one(int what, double x, double y, i64 lo, uint32_t span)
{
    switch(what) {
    case V_UNIFORM: return x + (y - x) * unit();
    case V_NORMAL: return x + y * gauss();
    case V_EXP: return -log(1.0 - unit()) * x;
    case V_POISSON: return poisson(x);
    case V_BINOMIAL: return binomial((int)x, y);
    case V_INT: return (double)(lo + upto(span));
    default: return unit();
    }
}
static mp_obj_t many(mp_obj_t size, int what, mp_obj_t x, mp_obj_t y, i64 lo, uint32_t span)
{
    bool whole = what >= V_POISSON;
    double u = 0, v = 0;
    int sh[ND], nd = 0;
    arr_t *ax = NULL, *ay = NULL;
    /* (a mean or an end may be an array: a number for each) */
    if(x != MP_OBJ_NULL && IS_ARR(x) && ARR(x)->nd) ax = ARR(x);
    else if(x != MP_OBJ_NULL) u = np_f64(x);
    if(y != MP_OBJ_NULL && IS_ARR(y) && ARR(y)->nd) ay = ARR(y);
    else if(y != MP_OBJ_NULL) v = np_f64(y);
    if(what == V_NORMAL && v < 0) VALUE("scale < 0");
    if(GIVEN(size)) nd = np_shape_arg(size, sh);
    else if(ax && ay) nd = np_shapes(ax, ay, sh);
    else if(ax || ay) { arr_t *z = ax ? ax : ay; nd = z->nd; memcpy(sh, z->sh, sizeof sh); }
    if(ax) ax = np_flat(np_stretch(ax, nd, sh), T_F64);
    if(ay) ay = np_flat(np_stretch(ay, nd, sh), T_F64);
    arr_t *r = np_new(whole ? T_I64 : T_F64, nd, sh);
    for(int i = 0; i < r->n; i++) {
        double d = one(what, ax ? D(ax)[i] : u, ay ? D(ay)[i] : v, lo, span);
        if(whole) I(r)[i] = (i64)d; else D(r)[i] = d;
        if(!(i & 63)) np_tick(1024);
    }
    return np_ret(r);
}
static mp_obj_t rand_(size_t n, mp_obj_t const *v) { return many(n ? mp_obj_new_tuple(n, v) : MP_OBJ_NULL, V_UNIT, MP_OBJ_NULL, MP_OBJ_NULL, 0, 0); }
static mp_obj_t randn_(size_t n, mp_obj_t const *v) { return many(n ? mp_obj_new_tuple(n, v) : MP_OBJ_NULL, V_NORMAL, mp_obj_new_float(0), mp_obj_new_float(1), 0, 0); }
MP_DEFINE_CONST_FUN_OBJ_VAR(np_rand_obj, 0, rand_);
MP_DEFINE_CONST_FUN_OBJ_VAR(np_randn_obj, 0, randn_);
#define F0 mp_obj_new_float(0)
#define F1 mp_obj_new_float(1)
#define SO(o, d) (GIVEN(o) ? (np_scalar_dt(o) >= 0 ? (o) : OBJ(np_array(o, -1))) : (d))
NPF(r_random, NPQ(random), 0, NPQ(size)) { return many(a[0], V_UNIT, MP_OBJ_NULL, MP_OBJ_NULL, 0, 0); }
NPF(r_uniform, NPQ(uniform), 0, NPQ(low), NPQ(high), NPQ(size)) { return many(a[2], V_UNIFORM, SO(a[0], F0), SO(a[1], F1), 0, 0); }
NPF(r_normal, NPQ(normal), 0, NPQ(loc), NPQ(scale), NPQ(size)) { return many(a[2], V_NORMAL, SO(a[0], F0), SO(a[1], F1), 0, 0); }
NPF(r_standard_normal, NPQ(standard_normal), 0, NPQ(size)) { return many(a[0], V_NORMAL, F0, F1, 0, 0); }
NPF(r_exponential, NPQ(exponential), 0, NPQ(scale), NPQ(size)) { return many(a[1], V_EXP, SO(a[0], F1), MP_OBJ_NULL, 0, 0); }
NPF(r_poisson, NPQ(poisson), 0, NPQ(lam), NPQ(size)) { return many(a[1], V_POISSON, SO(a[0], F1), MP_OBJ_NULL, 0, 0); }
NPF(r_binomial, NPQ(binomial), 2, NPQ(n), NPQ(p), NPQ(size)) { return many(a[2], V_BINOMIAL, SO(a[0], F1), SO(a[1], F1), 0, 0); }
NPF(r_randint, NPQ(randint), 1, NPQ(low), NPQ(high), NPQ(size), NPQ(dtype), NPQ(endpoint))
{
    i64 lo = 0, hi;
    if(GIVEN(a[1])) { lo = np_i64(a[0]); hi = np_i64(a[1]); }
    else hi = np_i64(a[0]);
    if(YES(a[4], false)) hi++;
    if(hi <= lo) VALUE(GIVEN(a[1]) ? "low >= high" : "high <= 0");
    if(hi - lo > 0x100000000LL) VALUE("randint: the range is longer than 2**32");
    mp_obj_t r = many(a[2], V_INT, MP_OBJ_NULL, MP_OBJ_NULL, lo, (uint32_t)(hi - lo - 1));
    return GIVEN(a[3]) ? np_ret(np_copy_as(np_array(r, -1), np_dt_of(a[3]))) : r;
}
static arr_t *shuffled(int n)
{
    arr_t *r = np_new1(T_I64, n);
    for(int i = 0; i < n; i++) I(r)[i] = i;
    for(int i = n - 1; i > 0; i--) { int j = (int)upto(i); i64 t = I(r)[i]; I(r)[i] = I(r)[j]; I(r)[j] = t; }
    np_tick(n * 4);
    return r;
}
NPF(r_permutation, NPQ(permutation), 1, NPQ(x))
{
    if(mp_obj_is_int(a[0])) return OBJ(shuffled(np_len(a[0])));
    arr_t *x = np_array(a[0], -1);
    if(!x->nd) np_no(&mp_type_IndexError, "x must be an integer or at least 1-dimensional");
    return np_subscr(OBJ(x), OBJ(shuffled(x->sh[0])), MP_OBJ_SENTINEL);
}
NPF(r_shuffle, NPQ(shuffle), 1, NPQ(x))
{
    if(!IS_ARR(a[0])) {                 /* a list, in its place */
        size_t n;
        mp_obj_t *v;
        if(!mp_obj_is_type(a[0], &mp_type_list)) TYPE("shuffle: a list or an array");
        mp_obj_get_array(a[0], &n, &v);
        for(int i = (int)n - 1; i > 0; i--) { int j = (int)upto(i); mp_obj_t t = v[i]; v[i] = v[j]; v[j] = t; }
        return mp_const_none;
    }
    arr_t *x = ARR(a[0]);
    if(!x->nd) TYPE("shuffle: a list or an array");
    np_put(x, ARR(np_subscr(a[0], OBJ(shuffled(x->sh[0])), MP_OBJ_SENTINEL)));
    return mp_const_none;
}
NPF(r_choice, NPQ(choice), 1, NPQ(a), NPQ(size), NPQ(replace), NPQ(p))
{
    /* (a list may hold anything: words too) */
    size_t n;
    mp_obj_t *v = NULL;
    arr_t *x = NULL, *at;
    if(mp_obj_is_int(a[0])) n = np_len(a[0]);
    else if(IS_ARR(a[0])) { x = ARR(a[0]); if(x->nd != 1) VALUE("a must be 1-dimensional"); n = x->n; }
    else {
        if(!mp_obj_is_type(a[0], &mp_type_list) && !mp_obj_is_type(a[0], &mp_type_tuple)) a[0] = mp_call_function_1(MP_OBJ_FROM_PTR(&mp_type_list), a[0]);
        mp_obj_get_array(a[0], &n, &v);
        bool numbers = n > 0;
        for(size_t i = 0; i < n; i++) numbers &= np_scalar_dt(v[i]) >= 0;
        if(numbers) { x = np_array(a[0], -1); v = NULL; }
    }
    if(!n) VALUE("'a' cannot be empty unless no samples are taken");
    int sh[ND] = { 0 }, nd = GIVEN(a[1]) ? np_shape_arg(a[1], sh) : 0, want = 1;
    for(int i = 0; i < nd; i++) want *= sh[i];
    bool again = YES(a[2], true);
    if(!again && want > (int)n) VALUE("Cannot take a larger sample than population when 'replace=False'");
    if(GIVEN(a[3])) {
        arr_t *p = np_flat(np_array(a[3], -1), T_F64), *c = np_new1(T_F64, (int)n);
        double s = 0;
        if(p->n != (int)n) VALUE("'a' and 'p' must have same size");
        for(size_t i = 0; i < n; i++) { if(!(D(p)[i] >= 0)) VALUE("probabilities are not non-negative"); D(c)[i] = s += D(p)[i]; }
        if(fabs(s - 1) > 1.5e-8) VALUE("probabilities do not sum to 1");
        for(size_t i = 0; i < n; i++) D(c)[i] /= s;
        at = np_new1(T_I64, want);
        bool *used = m_new0(bool, n + 1);
        for(int i = 0; i < want; i++) {
            size_t k;
            int tries = 0;
            do { double u = unit(); k = 0; while(k < n - 1 && u >= D(c)[k]) k++; if(++tries > 100000) VALUE("Fewer non-zero entries in p than size"); } while(!again && used[k]);
            used[k] = true;
            I(at)[i] = (i64)k;
        }
    }
    else if(again) { at = np_new1(T_I64, want); for(int i = 0; i < want; i++) I(at)[i] = upto((uint32_t)n - 1); }
    else at = shuffled((int)n);
    at->n = at->sh[0] = want;
    at = np_reshape(at, nd, sh);
    if(v) {
        if(!nd) return v[I(at)[0]];
        mp_obj_t l = mp_obj_new_list(0, NULL);
        for(int i = 0; i < want; i++) mp_obj_list_append(l, v[I(at)[i]]);
        return l;
    }
    if(!x) return np_ret(at);
    return nd ? np_subscr(OBJ(x), OBJ(at), MP_OBJ_SENTINEL) : np_get(x->dt, x->p + I(at)[0] * x->st[0]);
}
NPX(sum);
