/* CG100+ (V210NUMPY): numpy.fft, of one row of any length (np.h) */
#include "np.h"
#define Z(a) ((cpx *)(a)->p)

/* sign -1: there, +1: back (not divided by n). A power of 2: Cooley and Tukey's; any other length: the sum as it is written, n * n steps */
static arr_t *fft(arr_t *a, int n, int sign)
{
    if(a->nd != 1) VALUE("fft: one row of numbers only");
    a = np_flat(a, T_C128);
    if(n < 1) VALUE("Invalid number of FFT data points (%d) specified.", n);
    arr_t *x = np_new1(T_C128, n), *w = np_new1(T_C128, n), *r;
    for(int i = 0; i < n; i++) {
        Z(x)[i] = i < a->n ? Z(a)[i] : (cpx){ 0, 0 };
        double t = sign * 2 * M_PI * i / n;
        /* (the quarters exactly: no 1e-16 beside a whole number) */
        Z(w)[i] = 8 * (long long)i % n ? (cpx){ cos(t), sin(t) } : (cpx[8]){ { 1, 0 }, { M_SQRT1_2, sign * M_SQRT1_2 }, { 0, sign }, { -M_SQRT1_2, sign * M_SQRT1_2 },
            { -1, 0 }, { -M_SQRT1_2, -sign * M_SQRT1_2 }, { 0, -sign }, { M_SQRT1_2, -sign * M_SQRT1_2 } }[8 * (long long)i / n];
    }
    if(n & (n - 1)) {
        r = np_new1(T_C128, n);
        for(int k = 0; k < n; k++) {
            cpx s = { 0, 0 };
            for(int i = 0, j = 0; i < n; i++, j = j + k >= n ? j + k - n : j + k) {
                cpx u = Z(x)[i], v = Z(w)[j];
                s.re += u.re * v.re - u.im * v.im;
                s.im += u.re * v.im + u.im * v.re;
            }
            Z(r)[k] = s;
            mpy129_work(1 + n / 4);
        }
        return r;
    }
    for(int i = 1, j = 0; i < n; i++) {
        int b = n >> 1;
        for(; j & b; b >>= 1) j ^= b;
        j ^= b;
        if(i < j) { cpx t = Z(x)[i]; Z(x)[i] = Z(x)[j]; Z(x)[j] = t; }
    }
    for(int m = 2; m <= n; m *= 2) {
        for(int i = 0; i < n; i += m) for(int j = 0; j < m / 2; j++) {
            cpx u = Z(x)[i + j], v = Z(x)[i + j + m / 2], c = Z(w)[j * (n / m)], t = { v.re * c.re - v.im * c.im, v.re * c.im + v.im * c.re };
            Z(x)[i + j] = (cpx){ u.re + t.re, u.im + t.im };
            Z(x)[i + j + m / 2] = (cpx){ u.re - t.re, u.im - t.im };
        }
        mpy129_work(1 + n / 2);
    }
    return x;
}
static int length(mp_obj_t n, int all) { return GIVEN(n) ? mp_obj_get_int(n) : all; }
NPF(f_fft, NPQ(fft), 1, NPQ(a), NPQ(n)) { arr_t *x = np_array(a[0], -1); return OBJ(fft(x, length(a[1], x->n), -1)); }
NPF(f_ifft, NPQ(ifft), 1, NPQ(a), NPQ(n))
{
    arr_t *x = np_array(a[0], -1);
    x = fft(x, length(a[1], x->n), 1);
    for(int i = 0; i < x->n; i++) { Z(x)[i].re /= x->n; Z(x)[i].im /= x->n; }
    return OBJ(x);
}
NPF(f_rfft, NPQ(rfft), 1, NPQ(a), NPQ(n))
{
    arr_t *x = np_array(a[0], -1);
    x = fft(x, length(a[1], x->n), -1);
    x->sh[0] = x->n = x->n / 2 + 1;
    return OBJ(x);
}
NPF(f_fftfreq, NPQ(fftfreq), 1, NPQ(n), NPQ(d))
{
    int n = mp_obj_get_int(a[0]);
    if(n < 1) VALUE("n should be positive");
    double d = GIVEN(a[1]) ? np_f64(a[1]) : 1;
    arr_t *r = np_new1(T_F64, n);
    for(int i = 0; i < n; i++) ((double *)r->p)[i] = (i < (n + 1) / 2 ? i : i - n) / (n * d);
    return OBJ(r);
}
