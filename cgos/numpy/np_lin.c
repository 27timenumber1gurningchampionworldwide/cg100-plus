/* CG100+ (V210NUMPY): numpy.linalg, products of matrices, and the polynomials (np.h) */
#include "np.h"

MP_DEFINE_CONST_OBJ_TYPE(np_linerr_type, MP_QSTR_LinAlgError, MP_TYPE_FLAG_NONE, make_new, mp_obj_exception_make_new, print, mp_obj_exception_print, attr, mp_obj_exception_attr, parent, &mp_type_ValueError);
#define LINERR(s) np_no(&np_linerr_type, s)

/* two dimensions, one block, type dt */
static arr_t *matrix(mp_obj_t o, int dt, bool square)
{
    arr_t *a = np_array(o, -1);
    char t[48];
    if(a->nd != 2) np_no(&np_linerr_type, "%d-dimensional array given. Array must be two-dimensional", a->nd);
    if(square && a->sh[0] != a->sh[1]) LINERR("Last 2 dimensions of the array must be square");
    (void)t;
    return np_flat(a, dt);
}
static arr_t *own_matrix(mp_obj_t o, int dt, bool square) { arr_t *a = matrix(o, dt, square); return IS_ARR(o) && a->own == ARR(o)->own ? np_copy_as(a, -1) : a; }
#define D(a) ((double *)(a)->p)
#define C(a) ((cpx *)(a)->p)
static bool complex_(mp_obj_t *o) { arr_t *a = np_array(*o, -1); *o = OBJ(a); return a->dt == T_C128; }

//--- products ------------------------------------------------------------------------------------------

mp_obj_t np_matmul(mp_obj_t l, mp_obj_t r)
{
    arr_t *a = np_array(l, -1), *b = np_array(r, -1);
    if(!a->nd || !b->nd) return np_binary(B_MUL, l, r);
    int dt = np_promote(a->dt, b->dt), k = np_kind[dt], na = a->nd, nb = b->nd;
    if(na > 2 || nb > 2) VALUE("matmul: arrays of one or two dimensions only");
    int r0 = na == 1 ? 1 : a->sh[0], n = a->sh[na - 1], c0 = nb == 1 ? 1 : b->sh[1];
    if(n != b->sh[0]) {
        char s[48], t[48];
        np_shape_text(s, na, a->sh);
        np_shape_text(t, nb, b->sh);
        VALUE("shapes %s and %s not aligned: %d (dim %d) != %d (dim 0)", s, t, n, na - 1, b->sh[0]);
    }
    int work = k == K_I ? T_I64 : k == K_F ? T_F64 : T_C128;
    a = np_flat(a, work);
    b = np_flat(b, work);
    arr_t *o = np_new2(work, r0, c0);
    /* row by row of b, so that both are gone through in order */
    #define MUL(T, SUM) for(int i = 0; i < r0; i++) { T *q = (T *)o->p + i * c0; memset((void *)q, 0, c0 * sizeof *q); \
        for(int m = 0; m < n; m++) { T x = ((T *)a->p)[i * n + m]; T const *y = (T const *)b->p + m * c0; for(int j = 0; j < c0; j++) { SUM } np_tick(c0 * 4); } }
    if(k == K_I) { MUL(i64, q[j] += x * y[j];) }
    else if(k == K_F) { MUL(double, q[j] += x * y[j];) }
    else { MUL(cpx, q[j].re += x.re * y[j].re - x.im * y[j].im; q[j].im += x.re * y[j].im + x.im * y[j].re;) }
    if(dt == T_BOOL) o = np_copy_as(o, T_BOOL);
    else if(dt != work) o = np_copy_as(o, dt);
    int sh[2], nd = 0;
    if(na == 2) sh[nd++] = r0;
    if(nb == 2) sh[nd++] = c0;
    return np_ret(np_reshape(o, nd, sh));
}
NPF(dot, NPQ(dot), 2, NPQ(a), NPQ(b)) { return np_matmul(a[0], a[1]); }
NPF(matmul, NPQ(matmul), 2, NPQ(a), NPQ(b)) { return np_matmul(a[0], a[1]); }
NPF(vdot, NPQ(vdot), 2, NPQ(a), NPQ(b))
{
    arr_t *x = np_array(a[0], -1), *y = np_array(a[1], -1);
    if(x->dt == T_C128) x = np_un(U_CONJ, x);
    return np_matmul(OBJ(np_reshape(x, 1, (int[]){ x->n })), OBJ(np_reshape(y, 1, (int[]){ y->n })));
}
NPF(inner, NPQ(inner), 2, NPQ(a), NPQ(b))
{
    arr_t *y = np_array(a[1], -1);
    return np_matmul(a[0], y->nd == 2 ? OBJ(np_swap(y, 0, 1)) : OBJ(y));
}
NPF(outer, NPQ(outer), 2, NPQ(a), NPQ(b))
{
    arr_t *x = np_array(a[0], -1), *y = np_array(a[1], -1);
    return OBJ(np_bin(B_MUL, np_reshape(x, 2, (int[]){ x->n, 1 }), np_reshape(y, 2, (int[]){ 1, y->n })));
}
NPF(kron, NPQ(kron), 2, NPQ(a), NPQ(b))
{
    arr_t *x = np_array(a[0], -1), *y = np_array(a[1], -1);
    if(x->nd == 1 && y->nd == 1) { arr_t *o = np_bin(B_MUL, np_reshape(x, 2, (int[]){ x->n, 1 }), np_reshape(y, 2, (int[]){ 1, y->n })); return OBJ(np_reshape(o, 1, (int[]){ o->n })); }
    if(x->nd != 2 || y->nd != 2) VALUE("kron: two vectors or two matrices");
    arr_t *o = np_bin(B_MUL, np_reshape(x, 4, (int[]){ x->sh[0], 1, x->sh[1], 1 }), np_reshape(y, 4, (int[]){ 1, y->sh[0], 1, y->sh[1] }));
    return OBJ(np_reshape(o, 2, (int[]){ x->sh[0] * y->sh[0], x->sh[1] * y->sh[1] }));
}
NPF(cross, NPQ(cross), 2, NPQ(a), NPQ(b))
{
    arr_t *x = np_array(a[0], -1), *y = np_array(a[1], -1);
    if(!x->nd || !y->nd || (x->sh[x->nd - 1] | 1) != 3 || (y->sh[y->nd - 1] | 1) != 3) VALUE("incompatible dimensions for cross product (dimension must be 2 or 3)");
    int dx = x->sh[x->nd - 1], dy = y->sh[y->nd - 1];
    arr_t *u[3], *v[3], *zero = np_copy_as(np_array(MP_OBJ_NEW_SMALL_INT(0), -1), T_I64), *o[3];
    for(int i = 0; i < 3; i++) { u[i] = i < dx ? np_at(x, x->nd - 1, i) : zero; v[i] = i < dy ? np_at(y, y->nd - 1, i) : zero; }
    #define PART(i, j) np_bin(B_SUB, np_bin(B_MUL, u[i], v[j]), np_bin(B_MUL, u[j], v[i]))
    o[2] = PART(0, 1);
    if(dx == 2 && dy == 2) return np_ret(o[2]);
    o[0] = PART(1, 2);
    o[1] = PART(2, 0);
    int sh[ND];
    memcpy(sh, o[0]->sh, sizeof sh);
    sh[o[0]->nd] = 3;
    arr_t *r = np_new(o[0]->dt, o[0]->nd + 1, sh);
    for(int i = 0; i < 3; i++) { arr_t *at = np_at(r, r->nd - 1, i); np_put(at, o[i]); }
    return OBJ(r);
}

//--- systems of equations ----------------------------------------------------------------------------------

bool np_lu(double *a, int n, int *perm, int *sign)
{
    *sign = 1;
    for(int i = 0; i < n; i++) {
        int p = i;
        for(int r = i + 1; r < n; r++) if(fabs(a[r * n + i]) > fabs(a[p * n + i])) p = r;
        perm[i] = p;
        if(a[p * n + i] == 0) return false;
        if(p != i) { *sign = -*sign; for(int c = 0; c < n; c++) { double t = a[i * n + c]; a[i * n + c] = a[p * n + c]; a[p * n + c] = t; } }
        double over = a[i * n + i];
        for(int r = i + 1; r < n; r++) {
            double f = a[r * n + i];
            if(f == 0) continue;
            f = a[r * n + i] = f / over;
            double *x = a + r * n, *y = a + i * n;
            for(int c = i + 1; c < n; c++) x[c] -= f * y[c];
        }
        np_tick((n - i) * (n - i));
    }
    return true;
}
/* b: m columns, the answer in its place */
void np_lu_solve(double const *lu, int n, int const *perm, double *b, int m)
{
    for(int i = 0; i < n; i++) if(perm[i] != i) for(int c = 0; c < m; c++) { double t = b[i * m + c]; b[i * m + c] = b[perm[i] * m + c]; b[perm[i] * m + c] = t; }
    for(int i = 1; i < n; i++) {
        for(int j = 0; j < i; j++) { double f = lu[i * n + j]; if(f != 0) for(int c = 0; c < m; c++) b[i * m + c] -= f * b[j * m + c]; }
        np_tick(i * m);
    }
    for(int i = n - 1; i >= 0; i--) {
        for(int j = i + 1; j < n; j++) { double f = lu[i * n + j]; if(f != 0) for(int c = 0; c < m; c++) b[i * m + c] -= f * b[j * m + c]; }
        for(int c = 0; c < m; c++) b[i * m + c] /= lu[i * n + i];
        np_tick((n - i) * m);
    }
}
/* a complex system of n is a real one of 2 n: [[re, -im], [im, re]] */
static arr_t *twice(arr_t *a)
{
    int n = a->sh[0], m = a->sh[1];
    arr_t *r = np_new2(T_F64, 2 * n, 2 * m);
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) {
        cpx c = C(a)[i * m + j];
        D(r)[i * 2 * m + j] = D(r)[(i + n) * 2 * m + j + m] = c.re;
        D(r)[i * 2 * m + j + m] = -c.im;
        D(r)[(i + n) * 2 * m + j] = c.im;
    }
    return r;
}
static arr_t *once(arr_t *r)
{
    int n = r->sh[0] / 2, m = r->sh[1] / 2;
    arr_t *a = np_new2(T_C128, n, m);
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) C(a)[i * m + j] = (cpx){ D(r)[i * 2 * m + j], D(r)[(i + n) * 2 * m + j] };
    return a;
}
static void solve(arr_t *a, arr_t *b)       /* both are lost; the answer in b */
{
    int n = a->sh[0], sign, *perm = m_new(int, n + 1);
    if(!np_lu(D(a), n, perm, &sign)) LINERR("Singular matrix");
    np_lu_solve(D(a), n, perm, D(b), b->sh[1]);
}
NPF(solve, NPQ(solve), 2, NPQ(a), NPQ(b))
{
    bool cx = complex_(&a[0]) | complex_(&a[1]);
    int dt = cx ? T_C128 : T_F64;
    arr_t *m = own_matrix(a[0], dt, true), *b = ARR(a[1]);
    bool vec = b->nd == 1;
    if(!b->nd || b->nd > 2 || b->sh[0] != m->sh[0]) VALUE("solve: Input operand 1 has a mismatch in its core dimension 0 (size %d is different from %d)", b->nd ? b->sh[0] : 0, m->sh[0]);
    b = np_copy_as(np_reshape(b, 2, (int[]){ b->sh[0], vec ? 1 : b->sh[1] }), dt);
    if(cx) { b = twice(b); solve(twice(m), b); b = once(b); }
    else solve(m, b);
    return OBJ(vec ? np_reshape(b, 1, (int[]){ b->n }) : b);
}
static arr_t *identity(int n)
{
    arr_t *a = np_new2(T_F64, n, n);
    memset(a->p, 0, (size_t)n * n * 8);
    for(int i = 0; i < n; i++) D(a)[i * n + i] = 1;
    return a;
}
static arr_t *inverse(mp_obj_t o)
{
    bool cx = complex_(&o);
    arr_t *m = own_matrix(o, cx ? T_C128 : T_F64, true), *b = identity(m->sh[0] * (cx ? 2 : 1));
    solve(cx ? twice(m) : m, b);
    return cx ? once(b) : b;
}
NPF(inv, NPQ(inv), 1, NPQ(a)) { return OBJ(inverse(a[0])); }
NPF(det, NPQ(det), 1, NPQ(a))
{
    if(!complex_(&a[0])) {
        arr_t *m = own_matrix(a[0], T_F64, true);
        int n = m->sh[0], sign, *perm = m_new(int, n + 1);
        bool ok = np_lu(D(m), n, perm, &sign);
        double d = ok ? sign : 0;
        for(int i = 0; ok && i < n; i++) d *= D(m)[i * n + i];
        return mp_obj_new_float(d);
    }
    /* complex: the product of its characteristic roots would do; plain elimination is shorter */
    arr_t *m = own_matrix(a[0], T_C128, true);
    int n = m->sh[0];
    cpx *v = C(m), d = { 1, 0 };
    #define TIMES(x, y) ((cpx){ (x).re * (y).re - (x).im * (y).im, (x).re * (y).im + (x).im * (y).re })
    for(int i = 0; i < n; i++) {
        int p = i;
        for(int r = i + 1; r < n; r++) if(hypot(v[r * n + i].re, v[r * n + i].im) > hypot(v[p * n + i].re, v[p * n + i].im)) p = r;
        cpx x = v[p * n + i];
        double q = x.re * x.re + x.im * x.im;
        if(q == 0) return mp_obj_new_complex(0, 0);
        if(p != i) { d.re = -d.re; d.im = -d.im; for(int c = 0; c < n; c++) { cpx t = v[i * n + c]; v[i * n + c] = v[p * n + c]; v[p * n + c] = t; } }
        d = TIMES(d, x);
        cpx inv = { x.re / q, -x.im / q };
        for(int r = i + 1; r < n; r++) {
            cpx f = TIMES(v[r * n + i], inv);
            for(int c = i; c < n; c++) { cpx t = TIMES(f, v[i * n + c]); v[r * n + c].re -= t.re; v[r * n + c].im -= t.im; }
        }
        np_tick((n - i) * (n - i) * 4);
    }
    return mp_obj_new_complex(d.re, d.im);
}
NPF(matrix_power, NPQ(matrix_power), 2, NPQ(a), NPQ(n))
{
    arr_t *m = np_array(a[0], -1);
    int e = mp_obj_get_int(a[1]);
    if(m->nd != 2 || m->sh[0] != m->sh[1]) LINERR("Last 2 dimensions of the array must be square");
    if(e < 0) { m = inverse(OBJ(m)); e = -e; }
    mp_obj_t r = MP_OBJ_NULL, x = OBJ(m);
    if(!e) return OBJ(np_copy_as(identity(m->sh[0]), m->dt));
    for(; e; e >>= 1) { if(e & 1) r = r == MP_OBJ_NULL ? x : np_matmul(r, x); if(e > 1) x = np_matmul(x, x); }
    return r;
}

//--- QR, Cholesky, least squares ------------------------------------------------------------------------------

/* Householder, as LAPACK does it: a (m by n) becomes R, with each reflection's vector under it; tau its factor */
static void householder(double *a, int m, int n, double *tau)
{
    for(int i = 0; i < n && i < m; i++) {
        double s = 0, x = a[i * n + i];
        for(int r = i + 1; r < m; r++) s = hypot(s, a[r * n + i]);
        if(s == 0) { tau[i] = 0; continue; }
        double b = -copysign(hypot(x, s), x);
        tau[i] = (b - x) / b;
        for(int r = i + 1; r < m; r++) a[r * n + i] /= x - b;
        a[i * n + i] = b;
        for(int c = i + 1; c < n; c++) {
            double t = a[i * n + c];
            for(int r = i + 1; r < m; r++) t += a[r * n + i] * a[r * n + c];
            t *= tau[i];
            a[i * n + c] -= t;
            for(int r = i + 1; r < m; r++) a[r * n + c] -= t * a[r * n + i];
        }
        np_tick((m - i) * (n - i) * 2);
    }
}
/* the reflections on b (m by k), the last first: Q b; or the first first: Q' b */
static void reflect(double const *a, int m, int n, double const *tau, double *b, int k, bool back)
{
    int q = n < m ? n : m;
    for(int z = 0; z < q; z++) {
        int i = back ? q - 1 - z : z;
        if(tau[i] == 0) continue;
        for(int c = 0; c < k; c++) {
            double t = b[i * k + c];
            for(int r = i + 1; r < m; r++) t += a[r * n + i] * b[r * k + c];
            t *= tau[i];
            b[i * k + c] -= t;
            for(int r = i + 1; r < m; r++) b[r * k + c] -= t * a[r * n + i];
        }
        np_tick((m - i) * k * 2);
    }
}
NPF(qr, NPQ(qr), 1, NPQ(a), NPQ(mode))
{
    if(complex_(&a[0])) TYPE("qr: real numbers only");
    arr_t *m = own_matrix(a[0], T_F64, false);
    int r = m->sh[0], n = m->sh[1], k = r < n ? r : n;
    double *tau = m_new(double, k + 1);
    householder(D(m), r, n, tau);
    bool full = GIVEN(a[1]) && !strcmp(mp_obj_str_get_str(a[1]), "complete");
    int kq = full ? r : k;
    arr_t *q = np_new2(T_F64, r, kq), *u = np_new2(T_F64, kq, n);
    memset(q->p, 0, (size_t)q->n * 8);
    for(int i = 0; i < kq; i++) D(q)[i * kq + i] = 1;
    reflect(D(m), r, n, tau, D(q), kq, true);
    for(int i = 0; i < kq; i++) for(int j = 0; j < n; j++) D(u)[i * n + j] = j >= i ? D(m)[i * n + j] : 0;
    if(GIVEN(a[1]) && !strcmp(mp_obj_str_get_str(a[1]), "r")) return OBJ(u);
    return np_tuple(2, OBJ(q), OBJ(u));
}
NPF(cholesky, NPQ(cholesky), 1, NPQ(a))
{
    if(complex_(&a[0])) TYPE("cholesky: real numbers only");
    arr_t *m = own_matrix(a[0], T_F64, true);
    int n = m->sh[0];
    double *v = D(m);
    for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) {
        if(j > i) { v[i * n + j] = 0; continue; }
        double s = v[i * n + j];
        for(int k = 0; k < j; k++) s -= v[i * n + k] * v[j * n + k];
        if(i == j && !(s > 0)) LINERR("Matrix is not positive definite");
        v[i * n + j] = i == j ? sqrt(s) : s / v[j * n + j];
        np_tick(j);
    }
    return OBJ(m);
}

/* singular values: A = U S V' by turning pairs of columns until all are square to each other (Jacobi). a: m by n, m >= n; becomes U S */
static void jacobi(double *a, int m, int n, double *v)
{
    for(int i = 0; i < n * n; i++) v[i] = i % (n + 1) == 0;
    for(int sweep = 0; sweep < 60; sweep++) {
        bool done = true;
        for(int p = 0; p < n - 1; p++) for(int q = p + 1; q < n; q++) {
            double x = 0, y = 0, z = 0;
            for(int i = 0; i < m; i++) { double s = a[i * n + p], t = a[i * n + q]; x += s * s; y += t * t; z += s * t; }
            np_tick(m * 6);
            if(fabs(z) <= 1e-16 * sqrt(x * y) || z == 0) continue;
            done = false;
            double w = (y - x) / (2 * z), t = copysign(1, w) / (fabs(w) + sqrt(1 + w * w)), c = 1 / sqrt(1 + t * t), s = c * t;
            for(int i = 0; i < m; i++) { double e = a[i * n + p], f = a[i * n + q]; a[i * n + p] = c * e - s * f; a[i * n + q] = s * e + c * f; }
            for(int i = 0; i < n; i++) { double e = v[i * n + p], f = v[i * n + q]; v[i * n + p] = c * e - s * f; v[i * n + q] = s * e + c * f; }
        }
        if(done) return;
    }
}
/* u (m by k), s (k), vt (k by n), k the smaller of m and n; largest first */
static void svd(mp_obj_t o, arr_t **u, arr_t **s, arr_t **vt)
{
    if(complex_(&o)) TYPE("svd: real numbers only");
    arr_t *a = matrix(o, T_F64, false);
    bool wide = a->sh[1] > a->sh[0];
    a = np_copy_as(wide ? np_swap(a, 0, 1) : a, T_F64);
    int m = a->sh[0], n = a->sh[1];
    arr_t *v = np_new2(T_F64, n, n), *len = np_new1(T_F64, n);
    jacobi(D(a), m, n, D(v));
    for(int j = 0; j < n; j++) { double x = 0; for(int i = 0; i < m; i++) x = hypot(x, D(a)[i * n + j]); D(len)[j] = -x; }
    int *order = m_new(int, n + 1);
    np_sort_line(K_F, len->p, n, order);
    arr_t *us = np_new2(T_F64, m, n), *vs = np_new2(T_F64, n, n);
    *s = np_new1(T_F64, n);
    for(int j = 0; j < n; j++) {
        int k = order[j];
        double x = -D(len)[k];
        D(*s)[j] = x;
        for(int i = 0; i < m; i++) D(us)[i * n + j] = x > 0 ? D(a)[i * n + k] / x : 0;
        for(int i = 0; i < n; i++) D(vs)[j * n + i] = D(v)[i * n + k];
        if(x == 0) for(int e = 0; e < m; e++) {         /* no direction of its own: any that is square to the others */
            for(int i = 0; i < m; i++) D(us)[i * n + j] = i == e;
            for(int c = 0; c < j; c++) { double t = 0; for(int i = 0; i < m; i++) t += D(us)[i * n + c] * D(us)[i * n + j]; for(int i = 0; i < m; i++) D(us)[i * n + j] -= t * D(us)[i * n + c]; }
            double t = 0;
            for(int i = 0; i < m; i++) t = hypot(t, D(us)[i * n + j]);
            if(t > 0.1 / m) { for(int i = 0; i < m; i++) D(us)[i * n + j] /= t; break; }
        }
    }
    *u = wide ? np_copy_as(np_swap(vs, 0, 1), -1) : us;
    *vt = wide ? np_copy_as(np_swap(us, 0, 1), -1) : vs;
}
/* u's columns (m by k, at right angles, of length 1) and more of them, to m by m */
static arr_t *completed(arr_t *u)
{
    int m = u->sh[0], k = u->sh[1];
    arr_t *r = np_new2(T_F64, m, m);
    for(int i = 0; i < m; i++) for(int j = 0; j < k; j++) D(r)[i * m + j] = D(u)[i * k + j];
    for(int e = 0; e < m && k < m; e++) {
        for(int i = 0; i < m; i++) D(r)[i * m + k] = i == e;
        for(int twice = 0; twice < 2; twice++) for(int c = 0; c < k; c++) {
            double t = 0;
            for(int i = 0; i < m; i++) t += D(r)[i * m + c] * D(r)[i * m + k];
            for(int i = 0; i < m; i++) D(r)[i * m + k] -= t * D(r)[i * m + c];
        }
        double t = 0;
        for(int i = 0; i < m; i++) t = hypot(t, D(r)[i * m + k]);
        if(t < 0.1 / m) continue;
        for(int i = 0; i < m; i++) D(r)[i * m + k] /= t;
        k++;
    }
    return r;
}
NPF(svd, NPQ(svd), 1, NPQ(a), NPQ(full_matrices), NPQ(compute_uv))
{
    arr_t *u, *s, *vt;
    svd(a[0], &u, &s, &vt);
    if(!YES(a[2], true)) return OBJ(s);
    if(YES(a[1], true)) {           /* all of the directions: those that are left, square to the others */
        if(u->sh[0] > u->sh[1]) u = completed(u);
        if(vt->sh[1] > vt->sh[0]) vt = np_copy_as(np_swap(completed(np_copy_as(np_swap(vt, 0, 1), -1)), 0, 1), -1);
    }
    return np_tuple(3, OBJ(u), OBJ(s), OBJ(vt));
}
NPF(svdvals, NPQ(svdvals), 1, NPQ(x)) { arr_t *u, *s, *vt; svd(a[0], &u, &s, &vt); return OBJ(s); }
static int rank_of(arr_t *s, int most, double rcond)
{
    double cut = s->n ? D(s)[0] * (rcond >= 0 ? rcond : most * 2.220446049250313e-16) : 0;
    int r = 0;
    for(int i = 0; i < s->n; i++) r += D(s)[i] > cut;
    return r;
}
NPF(matrix_rank, NPQ(matrix_rank), 1, NPQ(A))
{
    arr_t *u, *s, *vt;
    svd(a[0], &u, &s, &vt);
    return MP_OBJ_NEW_SMALL_INT(rank_of(s, u->sh[0] > vt->sh[1] ? u->sh[0] : vt->sh[1], -1));
}
/* V S^-1 U' */
static arr_t *pseudo(mp_obj_t o, double rcond, arr_t **s, int *rank)
{
    arr_t *u, *vt;
    svd(o, &u, s, &vt);
    int k = (*s)->n, r = *rank = rank_of(*s, u->sh[0] > vt->sh[1] ? u->sh[0] : vt->sh[1], rcond);
    for(int i = 0; i < k; i++) for(int j = 0; j < vt->sh[1]; j++) D(vt)[i * vt->sh[1] + j] *= i < r ? 1 / D(*s)[i] : 0;
    return ARR(np_matmul(OBJ(np_swap(vt, 0, 1)), OBJ(np_swap(u, 0, 1))));
}
NPF(pinv, NPQ(pinv), 1, NPQ(a), NPQ(rcond)) { arr_t *s; int r; return OBJ(pseudo(a[0], GIVEN(a[1]) ? np_f64(a[1]) : 1e-15, &s, &r)); }
NPF(lstsq, NPQ(lstsq), 2, NPQ(a), NPQ(b), NPQ(rcond))
{
    arr_t *s, *m = np_array(a[0], -1), *b = np_array(a[1], -1);
    int r;
    if(m->nd != 2) np_no(&np_linerr_type, "%d-dimensional array given. Array must be two-dimensional", m->nd);
    if(!b->nd || b->sh[0] != m->sh[0]) LINERR("Incompatible dimensions");
    mp_obj_t x = np_matmul(OBJ(pseudo(a[0], GIVEN(a[2]) ? np_f64(a[2]) : -1, &s, &r)), OBJ(b)), left = OBJ(np_new1(T_F64, 0));
    if(r == m->sh[1] && m->sh[0] > m->sh[1]) {
        mp_obj_t e = np_unary(U_SQUARE, np_binary(B_SUB, np_matmul(OBJ(m), x), OBJ(b)));
        NPX(sum);
        mp_obj_t q[4] = { e, MP_OBJ_NEW_SMALL_INT(0), MP_OBJ_NULL, MP_OBJ_NULL };
        left = npo_sum.fn(q);
        if(!IS_ARR(left)) left = OBJ(np_array(mp_obj_new_list(1, &left), -1));
    }
    return np_tuple(4, x, left, MP_OBJ_NEW_SMALL_INT(r), OBJ(s));
}
NPF(cond, NPQ(cond), 1, NPQ(x))
{
    arr_t *u, *s, *vt;
    svd(a[0], &u, &s, &vt);
    return mp_obj_new_float(D(s)[0] / D(s)[s->n - 1]);
}

static void norm_line(void *in, int n, void *out, void *ctx)
{
    double const *a = in, p = *(double *)ctx;
    double s = 0;
    if(p == 2) for(int i = 0; i < n; i++) s = s + a[i] * a[i];
    else if(isinf(p)) for(int i = 0; i < n; i++) { double x = fabs(a[i]); if(!i || (p > 0 ? x > s : x < s)) s = x; }
    else for(int i = 0; i < n; i++) s += p == 0 ? a[i] != 0 : p == 1 ? fabs(a[i]) : pow(fabs(a[i]), p);
    *(double *)out = p == 2 ? sqrt(s) : isinf(p) || p == 0 ? s : pow(s, 1 / p);
}
NPF(norm, NPQ(norm), 1, NPQ(x), NPQ(ord), NPQ(axis), NPQ(keepdims))
{
    arr_t *m = np_array(a[0], -1);
    double p = 2;
    if(m->dt == T_C128) m = np_un(U_ABS, m);
    bool fro = !GIVEN(a[1]) || mp_obj_is_str(a[1]);
    if(!fro) p = np_f64(a[1]);
    if(!fro && m->nd == 2 && !GIVEN(a[2])) {        /* a matrix's: the largest sum of a column, of a row, or its largest stretch */
        if(p == 2) { arr_t *u, *s, *vt; svd(OBJ(m), &u, &s, &vt); return mp_obj_new_float(D(s)[0]); }
        if(p != 1 && !(isinf(p) && p > 0)) VALUE("Invalid norm order for matrices.");
        double one = 1, inf = INFINITY;
        return np_ret(np_lines(np_lines(m, MP_OBJ_NEW_SMALL_INT(p == 1 ? 0 : 1), false, K_F, T_F64, -1, norm_line, &one), mp_const_none, false, K_F, T_F64, -1, norm_line, &inf));
    }
    return np_ret(np_lines(m, a[2], YES(a[3], false), K_F, T_F64, -1, norm_line, &p));
}

//--- eigenvalues ----------------------------------------------------------------------------------------------

/* all of them, by the QR method with double shifts on the matrix brought to Hessenberg form (EISPACK's elmhes and hqr) */
void np_eigvals(double *a, int n, cpx *w)
{
    #define A(i, j) a[(i) * n + (j)]
    for(int m = 1; m < n - 1; m++) {
        double x = 0;
        int i = m;
        for(int j = m; j < n; j++) if(fabs(A(j, m - 1)) > fabs(x)) { x = A(j, m - 1); i = j; }
        if(i != m) {
            for(int j = m - 1; j < n; j++) { double t = A(i, j); A(i, j) = A(m, j); A(m, j) = t; }
            for(int j = 0; j < n; j++) { double t = A(j, i); A(j, i) = A(j, m); A(j, m) = t; }
        }
        if(x != 0) for(i = m + 1; i < n; i++) {
            double y = A(i, m - 1);
            if(y == 0) continue;
            y /= x;
            for(int j = m - 1; j < n; j++) A(i, j) -= y * A(m, j);
            for(int j = 0; j < n; j++) A(j, m) += y * A(j, i);
        }
        np_tick(n * n);
    }
    for(int i = 2; i < n; i++) for(int j = 0; j < i - 1; j++) A(i, j) = 0;
    double norm = 0, t = 0;
    for(int i = 0; i < n; i++) for(int j = i ? i - 1 : 0; j < n; j++) norm += fabs(A(i, j));
    for(int nn = n - 1, its = 0; nn >= 0; ) {
        int l;
        for(l = nn; l > 0; l--) {
            double s = fabs(A(l - 1, l - 1)) + fabs(A(l, l));
            if(s == 0) s = norm;
            if(fabs(A(l, l - 1)) <= 2.2e-16 * s) { A(l, l - 1) = 0; break; }
        }
        double x = A(nn, nn);
        if(l == nn) { w[nn--] = (cpx){ x + t, 0 }; its = 0; continue; }
        double y = A(nn - 1, nn - 1), v = A(nn, nn - 1) * A(nn - 1, nn);
        if(l == nn - 1) {
            double p = 0.5 * (y - x), q = p * p + v, z = sqrt(fabs(q));
            x += t;
            if(q >= 0) {
                z = p + copysign(z, p);
                w[nn - 1].re = w[nn].re = x + z;
                if(z != 0) w[nn].re = x - v / z;
                w[nn - 1].im = w[nn].im = 0;
            }
            else { w[nn - 1] = (cpx){ x + p, z }; w[nn] = (cpx){ x + p, -z }; }
            nn -= 2;
            its = 0;
            continue;
        }
        if(its == 90) LINERR("Eigenvalues did not converge");
        if(its && its % 10 == 0) {
            t += x;
            for(int i = 0; i <= nn; i++) A(i, i) -= x;
            double s = fabs(A(nn, nn - 1)) + fabs(A(nn - 1, nn - 2));
            y = x = 0.75 * s;
            v = -0.4375 * s * s;
        }
        its++;
        int m;
        double p = 0, q = 0, r = 0, z;
        for(m = nn - 2; m >= l; m--) {
            z = A(m, m);
            double e = x - z, s = y - z;
            p = (e * s - v) / A(m + 1, m) + A(m, m + 1);
            q = A(m + 1, m + 1) - z - e - s;
            r = A(m + 2, m + 1);
            s = fabs(p) + fabs(q) + fabs(r);
            p /= s; q /= s; r /= s;
            if(m == l) break;
            double u = fabs(A(m, m - 1)) * (fabs(q) + fabs(r)), o = fabs(p) * (fabs(A(m - 1, m - 1)) + fabs(z) + fabs(A(m + 1, m + 1)));
            if(u <= 2.2e-16 * o) break;
        }
        for(int i = m + 2; i <= nn; i++) { A(i, i - 2) = 0; if(i != m + 2) A(i, i - 3) = 0; }
        for(int k = m; k <= nn - 1; k++) {
            if(k != m) {
                p = A(k, k - 1); q = A(k + 1, k - 1); r = k != nn - 1 ? A(k + 2, k - 1) : 0;
                if((x = fabs(p) + fabs(q) + fabs(r)) != 0) { p /= x; q /= x; r /= x; }
            }
            double s = copysign(sqrt(p * p + q * q + r * r), p);
            if(s == 0) continue;
            if(k == m) { if(l != m) A(k, k - 1) = -A(k, k - 1); }
            else A(k, k - 1) = -s * x;
            p += s; x = p / s; y = q / s; z = r / s; q /= p; r /= p;
            for(int j = k; j <= nn; j++) {
                p = A(k, j) + q * A(k + 1, j);
                if(k != nn - 1) { p += r * A(k + 2, j); A(k + 2, j) -= p * z; }
                A(k + 1, j) -= p * y;
                A(k, j) -= p * x;
            }
            int top = nn < k + 3 ? nn : k + 3;
            for(int i = l; i <= top; i++) {
                p = x * A(i, k) + y * A(i, k + 1);
                if(k != nn - 1) { p += z * A(i, k + 2); A(i, k + 2) -= p * r; }
                A(i, k + 1) -= p * q;
                A(i, k) -= p;
            }
        }
        np_tick(n * n);
    }
    #undef A
}
/* a symmetric one: turned until only the diagonal is left. The values from the smallest, the vectors as columns */
static void symmetric(double *a, int n, double *w, double *v)
{
    for(int i = 0; i < n * n; i++) v[i] = i % (n + 1) == 0;
    for(int sweep = 0; sweep < 60; sweep++) {
        double off = 0, all = 0;
        for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) { double x = a[i * n + j] * a[i * n + j]; all += x; if(i != j) off += x; }
        if(off <= 1e-34 * all || off == 0) break;
        for(int p = 0; p < n - 1; p++) for(int q = p + 1; q < n; q++) {
            double z = a[p * n + q];
            if(z == 0) continue;
            double h = (a[q * n + q] - a[p * n + p]) / (2 * z), t = copysign(1, h) / (fabs(h) + sqrt(1 + h * h)), c = 1 / sqrt(1 + t * t), s = c * t;
            for(int i = 0; i < n; i++) { double e = a[i * n + p], f = a[i * n + q]; a[i * n + p] = c * e - s * f; a[i * n + q] = s * e + c * f; }
            for(int i = 0; i < n; i++) { double e = a[p * n + i], f = a[q * n + i]; a[p * n + i] = c * e - s * f; a[q * n + i] = s * e + c * f; }
            a[p * n + q] = a[q * n + p] = 0;
            for(int i = 0; i < n; i++) { double e = v[i * n + p], f = v[i * n + q]; v[i * n + p] = c * e - s * f; v[i * n + q] = s * e + c * f; }
            np_tick(n * 12);
        }
    }
    int *o = m_new(int, n + 1);
    double *t = m_new(double, n * n + 1);
    for(int i = 0; i < n; i++) w[i] = a[i * n + i];
    np_sort_line(K_F, w, n, o);
    memcpy(t, v, (size_t)n * n * 8);
    for(int j = 0; j < n; j++) { w[j] = a[o[j] * n + o[j]]; for(int i = 0; i < n; i++) v[i * n + j] = t[i * n + o[j]]; }
}
static mp_obj_t eigh(mp_obj_t o, bool vectors)
{
    if(complex_(&o)) TYPE("eigh: real numbers only");
    arr_t *a = own_matrix(o, T_F64, true);
    int n = a->sh[0];
    for(int i = 0; i < n; i++) for(int j = i + 1; j < n; j++) D(a)[i * n + j] = D(a)[j * n + i];      /* (the lower half counts) */
    arr_t *w = np_new1(T_F64, n), *v = np_new2(T_F64, n, n);
    symmetric(D(a), n, D(w), D(v));
    /* each vector's largest number is positive: which of the two signs is as good as the other */
    for(int j = 0; j < n; j++) {
        int m = 0;
        for(int i = 1; i < n; i++) if(fabs(D(v)[i * n + j]) > fabs(D(v)[m * n + j]) * (1 + 1e-9)) m = i;
        if(D(v)[m * n + j] < 0) for(int i = 0; i < n; i++) D(v)[i * n + j] = -D(v)[i * n + j];
    }
    return vectors ? np_tuple(2, OBJ(w), OBJ(v)) : OBJ(w);
}
NPF(eigh, NPQ(eigh), 1, NPQ(a)) { return eigh(a[0], true); }
NPF(eigvalsh, NPQ(eigvalsh), 1, NPQ(a)) { return eigh(a[0], false); }

/* the vector of one value: (A - w I) x = b twice, from any b, with w moved a hair so that it can be solved */
static void vector(double const *a, int n, cpx w, double scale, arr_t *out, int col, int turn)
{
    bool cx = w.im != 0;
    int m = cx ? 2 * n : n, *perm = m_new(int, m + 1), sign;
    double *l = m_new(double, m * m + 1), *b = m_new(double, m + 1), tiny = scale * 2.2e-16;
    memset(l, 0, (size_t)m * m * 8);
    for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) {
        double x = a[i * n + j] - (i == j ? w.re + tiny * (1 + turn) : 0);
        l[i * m + j] = x;
        if(cx) l[(i + n) * m + j + n] = x;
    }
    if(cx) for(int i = 0; i < n; i++) { l[i * m + i + n] = w.im; l[(i + n) * m + i] = -w.im; }
    np_lu(l, m, perm, &sign);
    for(int i = 0; i < m; i++) if(l[i * m + i] == 0 || fabs(l[i * m + i]) < tiny * 1e-3) l[i * m + i] = tiny > 0 ? tiny : 1e-300;
    for(int i = 0; i < m; i++) b[i] = cx && i >= n ? 0 : 1 + 0.37 * ((i * (turn + 1)) % 5);
    for(int round = 0; round < 3; round++) {
        np_lu_solve(l, m, perm, b, 1);
        double big = 0, s = 0;
        for(int i = 0; i < m; i++) if(fabs(b[i]) > big) big = fabs(b[i]);
        for(int i = 0; i < m; i++) { b[i] /= big; s += b[i] * b[i]; }
        s = sqrt(s);
        for(int i = 0; i < m; i++) b[i] /= s;
    }
    /* length 1; the largest number positive (a complex one: real), as LAPACK leaves it */
    int k = 0;
    for(int i = 1; i < n; i++) if(hypot(b[i], cx ? b[i + n] : 0) > hypot(b[k], cx ? b[k + n] : 0) * (1 + 1e-9)) k = i;
    double r = hypot(b[k], cx ? b[k + n] : 0), c = b[k] / r, s = cx ? -b[k + n] / r : 0;
    for(int i = 0; i < n; i++) {
        double x = b[i], y = cx ? b[i + n] : 0;
        cpx z = { x * c - y * s, x * s + y * c };
        if(cx && i == k) z.im = 0;
        if(fabs(z.re) < 1e-16) z.re = 0;
        if(out->dt == T_C128) C(out)[i * n + col] = z;
        else D(out)[i * n + col] = z.re;
    }
    m_del(double, l, m * m + 1);
    m_del(double, b, m + 1);
    m_del(int, perm, m + 1);
}
static mp_obj_t eig(mp_obj_t o, bool vectors)
{
    if(complex_(&o)) TYPE("eig: a matrix of real numbers only");
    arr_t *a = matrix(o, T_F64, true);
    int n = a->sh[0];
    double *v = D(a), big = 0;
    bool same = true, tri = true, lower = true;
    for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) {
        double x = v[i * n + j];
        if(!isfinite(x)) LINERR("Array must not contain infs or NaNs");
        same &= x == v[j * n + i];
        if(j < i) tri &= x == 0;
        if(j > i) lower &= x == 0;
        if(fabs(x) > big) big = fabs(x);
    }
    cpx *w = m_new(cpx, n + 1);
    if(tri || lower) for(int i = 0; i < n; i++) w[i] = (cpx){ v[i * n + i], 0 };
    else {
        arr_t *h = np_copy_as(a, -1);
        np_eigvals(D(h), n, w);
    }
    if(same) {          /* the values as above; their vectors square to each other */
        arr_t *h = np_copy_as(a, -1), *x = np_new1(T_F64, n), *q = np_new2(T_F64, n, n), *z = np_new2(T_F64, n, n), *r = np_new1(T_F64, n);
        symmetric(D(h), n, D(x), D(q));
        bool *used = m_new0(bool, n + 1);
        for(int j = 0; j < n; j++) {
            int k = -1;
            for(int i = 0; i < n; i++) if(!used[i] && (k < 0 || fabs(D(x)[i] - w[j].re) < fabs(D(x)[k] - w[j].re))) k = i;
            used[k] = true;
            D(r)[j] = D(x)[k];
            int m = 0;
            for(int i = 1; i < n; i++) if(fabs(D(q)[i * n + k]) > fabs(D(q)[m * n + k]) * (1 + 1e-9)) m = i;
            for(int i = 0; i < n; i++) D(z)[i * n + j] = D(q)[m * n + k] < 0 ? -D(q)[i * n + k] : D(q)[i * n + k];
        }
        return vectors ? np_tuple(2, OBJ(r), OBJ(z)) : OBJ(r);
    }
    bool cx = false;
    for(int i = 0; i < n; i++) cx |= w[i].im != 0;
    arr_t *r = np_new1(cx ? T_C128 : T_F64, n);
    np_store(r->dt, r->p, np_size[r->dt], n, K_C, w);
    if(!vectors) return OBJ(r);
    arr_t *q = np_new2(r->dt, n, n);
    for(int j = 0; j < n; j++) {
        int turn = 0;       /* a value that comes twice: another start finds another vector, if there is one */
        for(int i = 0; i < j; i++) turn += hypot(w[i].re - w[j].re, w[i].im - w[j].im) <= 1e-10 * big;
        vector(v, n, w[j], big, q, j, turn);
    }
    return np_tuple(2, OBJ(r), OBJ(q));
}
NPF(eig, NPQ(eig), 1, NPQ(a)) { return eig(a[0], true); }
NPF(eigvals, NPQ(eigvals), 1, NPQ(a)) { return eig(a[0], false); }

//--- polynomials: the highest power first --------------------------------------------------------------------------

static arr_t *coefs(mp_obj_t o)
{
    arr_t *p = np_array(o, -1);
    if(p->nd > 1) VALUE("a polynomial is one row of numbers");
    if(!p->nd) p = np_reshape(p, 1, (int[]){ 1 });
    return p;
}
static arr_t *value_at(arr_t *p, mp_obj_t x)
{
    arr_t *y = np_new(p->dt == T_BOOL ? T_I64 : p->dt, 0, NULL), *at = np_array(x, -1);
    memset(y->p, 0, np_size[y->dt]);
    y = np_bin(B_MUL, y, at);
    for(int i = 0; i < p->n; i++) y = np_bin(B_ADD, np_bin(B_MUL, y, at), np_at(p, 0, i));
    return y;
}
/* p without the zeros in front (one stays) */
static arr_t *trimmed(arr_t *p)
{
    int i = 0;
    while(i < p->n - 1 && !np_nonzero1(np_reshape(np_at(p, 0, i), 1, (int[]){ 1 }))->n) i++;
    arr_t *v = np_view(p);
    v->p += i * p->st[0];
    v->n = v->sh[0] = p->n - i;
    return v;
}
static arr_t *poly_add(arr_t *a, arr_t *b, int op)
{
    int n = a->n > b->n ? a->n : b->n, dt = np_promote(a->dt, b->dt);
    arr_t *x[2] = { a, b };
    for(int i = 0; i < 2; i++) {
        arr_t *w = np_new1(dt, n), *v = np_view(w);
        memset(w->p, 0, (size_t)n * np_size[dt]);
        v->n = v->sh[0] = x[i]->n;
        v->p += (n - x[i]->n) * v->st[0];
        np_put(v, x[i]);
        x[i] = w;
    }
    return np_bin(op, x[0], x[1]);
}
static arr_t *convolve(arr_t *a, arr_t *b)
{
    if(!a->n || !b->n) VALUE("v cannot be empty");
    int dt = np_promote(a->dt, b->dt), k = np_kind[dt], work = k == K_I ? T_I64 : k == K_F ? T_F64 : T_C128, n = a->n + b->n - 1;
    a = np_flat(a, work);
    b = np_flat(b, work);
    arr_t *o = np_new1(work, n);
    memset(o->p, 0, (size_t)n * np_size[work]);
    for(int i = 0; i < a->n; i++) {
        if(k == K_I) for(int j = 0; j < b->n; j++) ((i64 *)o->p)[i + j] += ((i64 *)a->p)[i] * ((i64 *)b->p)[j];
        else if(k == K_F) for(int j = 0; j < b->n; j++) D(o)[i + j] += D(a)[i] * D(b)[j];
        else for(int j = 0; j < b->n; j++) { cpx t = TIMES(C(a)[i], C(b)[j]); C(o)[i + j].re += t.re; C(o)[i + j].im += t.im; }
        np_tick(b->n * 2);
    }
    return dt == work ? o : np_copy_as(o, dt);
}
static arr_t *part_of(arr_t *a, int from, int n) { arr_t *v = np_view(a); v->p += from * a->st[0]; v->n = v->sh[0] = n; return v; }
static mp_obj_t conv(mp_obj_t *a, bool turn, char const *mode)
{
    arr_t *x = coefs(a[0]), *y = coefs(a[1]);
    if(GIVEN(a[2])) mode = mp_obj_str_get_str(a[2]);
    int big = x->n > y->n ? x->n : y->n, small = x->n > y->n ? y->n : x->n;
    if(turn) { y = np_view(y->dt == T_C128 ? np_un(U_CONJ, y) : y); y->p += (y->n - 1) * y->st[0]; y->st[0] = -y->st[0]; }
    arr_t *o = convolve(x, y);
    return OBJ(*mode == 'f' ? o : *mode == 's' ? part_of(o, (small - 1) / 2, big) : part_of(o, small - 1, big - small + 1));
}
NPF(convolve, NPQ(convolve), 2, NPQ(a), NPQ(v), NPQ(mode)) { return conv(a, false, "full"); }
NPF(correlate, NPQ(correlate), 2, NPQ(a), NPQ(v), NPQ(mode)) { return conv(a, true, "valid"); }

static arr_t *roots(arr_t *p)
{
    p = np_flat(trimmed(p), np_kind[p->dt] == K_C ? T_C128 : T_F64);
    if(p->dt == T_C128) TYPE("roots: real coefficients only");
    int n = p->n - 1, zero = 0;
    while(n > 0 && D(p)[n] == 0) { n--; zero++; }
    cpx *w = m_new0(cpx, n + zero + 1);
    if(n > 0) {
        double *a = m_new0(double, n * n + 1);
        for(int j = 0; j < n; j++) a[j] = -D(p)[j + 1] / D(p)[0];
        for(int i = 1; i < n; i++) a[i * n + i - 1] = 1;
        np_eigvals(a, n, w);
        /* two steps of Newton's: the last figures */
        for(int i = 0; i < n; i++) for(int s = 0; s < 2; s++) {
            cpx f = { D(p)[0], 0 }, g = { 0, 0 };
            for(int j = 1; j <= n; j++) { g = TIMES(g, w[i]); g.re += f.re; g.im += f.im; f = TIMES(f, w[i]); f.re += D(p)[j]; }
            double q = g.re * g.re + g.im * g.im;
            if(!(q > 0)) break;
            cpx d = { (f.re * g.re + f.im * g.im) / q, (f.im * g.re - f.re * g.im) / q };
            if(!(hypot(d.re, d.im) < 1e-6 * hypot(w[i].re, w[i].im))) break;
            w[i].re -= d.re;
            if(w[i].im != 0) w[i].im -= d.im;
        }
    }
    bool cx = false;
    for(int i = 0; i < n; i++) cx |= w[i].im != 0;
    arr_t *r = np_new1(cx ? T_C128 : T_F64, n + zero);
    np_store(r->dt, r->p, np_size[r->dt], r->n, K_C, w);
    return r;
}
static arr_t *from_roots(arr_t *r)
{
    arr_t *o = np_new1(T_I64, 1), *f = np_new1(r->dt == T_BOOL ? T_I64 : r->dt, 2);
    *(i64 *)o->p = 1;
    np_set(f->dt, f->p, MP_OBJ_NEW_SMALL_INT(1));
    for(int i = 0; i < r->n; i++) {
        np_put(part_of(f, 1, 1), np_un(U_NEG, np_array(OBJ(np_at(r, 0, i)), f->dt)));
        o = convolve(o, f);
    }
    return o;
}
static arr_t *derived(arr_t *p, int m)
{
    if(p->dt == T_BOOL) p = np_copy_as(p, T_I64);
    for(; m > 0; m--) {
        int n = p->n - 1;
        if(n < 1) { p = np_new1(p->dt, 0); break; }
        arr_t *k = np_new1(T_I64, n);
        for(int i = 0; i < n; i++) ((i64 *)k->p)[i] = n - i;
        p = np_bin(B_MUL, part_of(p, 0, n), k);
    }
    return p;
}
static arr_t *integrated(arr_t *p, int m, double c)
{
    for(; m > 0; m--) {
        int n = p->n;
        arr_t *o = np_new1(p->dt == T_C128 ? T_C128 : T_F64, n + 1), *k = np_new1(T_I64, n);
        for(int i = 0; i < n; i++) ((i64 *)k->p)[i] = n - i;
        np_put(part_of(o, 0, n), np_bin(B_DIV, p, k));
        np_set(o->dt, o->p + n * o->st[0], mp_obj_new_float(c));
        p = o;
    }
    return p;
}
static void divided(arr_t *u, arr_t *v, arr_t **q, arr_t **r)
{
    v = np_flat(trimmed(v), T_F64);
    u = np_copy_as(u, T_F64);
    if(D(v)[0] == 0) np_no(&mp_type_ZeroDivisionError, "division by zero");
    int n = u->n - v->n + 1;
    *q = np_new1(T_F64, n < 1 ? 1 : n);
    D(*q)[0] = 0;
    for(int i = 0; i < n; i++) {
        double f = D(*q)[i] = D(u)[i] / D(v)[0];
        for(int j = 0; j < v->n; j++) D(u)[i + j] -= f * D(v)[j];
    }
    int i = n < 0 ? 0 : n, from = 0;
    if(n >= 1) { from = i; if(from >= u->n) { from = u->n - 1; D(u)[from] = 0; } }
    while(from < u->n - 1 && fabs(D(u)[from]) <= 1e-14) from++;
    *r = np_copy_as(part_of(u, from, u->n - from), -1);
}
static void poly1d_or(mp_obj_t *o);
static mp_obj_t poly1d_new(arr_t *p);
static bool is_p1(mp_obj_t o);
NPF(polyval, NPQ(polyval), 2, NPQ(p), NPQ(x)) { poly1d_or(&a[0]); return np_ret(value_at(coefs(a[0]), a[1])); }
NPF(roots, NPQ(roots), 1, NPQ(p)) { poly1d_or(&a[0]); return OBJ(roots(coefs(a[0]))); }
NPF(poly, NPQ(poly), 1, NPQ(seq))
{
    arr_t *r = np_array(a[0], -1);
    if(r->nd == 2) { arr_t *w = own_matrix(a[0], T_F64, true); int n = w->sh[0]; cpx *e = m_new(cpx, n + 1); np_eigvals(D(w), n, e); r = np_new1(T_C128, n); memcpy(r->p, e, n * sizeof *e); }
    arr_t *o = np_copy_as(from_roots(coefs(OBJ(r))), r->dt == T_C128 ? T_C128 : T_F64);
    bool real = o->dt == T_C128;
    for(int i = 0; real && i < o->n; i++) real = fabs(C(o)[i].im) <= 1e-14 * (1 + fabs(C(o)[i].re));
    return OBJ(real ? np_un(U_REAL, o) : o);
}
#define TWO(id, make) NPF(id, NPQ(id), 2, NPQ(a1), NPQ(a2)) { bool p1 = is_p1(a[0]) || is_p1(a[1]); poly1d_or(&a[0]); poly1d_or(&a[1]); arr_t *r = make; return p1 ? poly1d_new(r) : OBJ(r); }
TWO(polyadd, poly_add(coefs(a[0]), coefs(a[1]), B_ADD))
TWO(polysub, poly_add(coefs(a[0]), coefs(a[1]), B_SUB))
TWO(polymul, convolve(coefs(a[0]), coefs(a[1])))
NPF(polydiv, NPQ(polydiv), 2, NPQ(u), NPQ(v)) { arr_t *q, *r; bool p1 = is_p1(a[0]) || is_p1(a[1]); poly1d_or(&a[0]); poly1d_or(&a[1]); divided(coefs(a[0]), coefs(a[1]), &q, &r); return p1 ? np_tuple(2, poly1d_new(q), poly1d_new(r)) : np_tuple(2, OBJ(q), OBJ(r)); }
NPF(polyder, NPQ(polyder), 1, NPQ(p), NPQ(m)) { bool p1 = is_p1(a[0]); poly1d_or(&a[0]); arr_t *r = derived(coefs(a[0]), GIVEN(a[1]) ? mp_obj_get_int(a[1]) : 1); return p1 ? poly1d_new(r) : OBJ(r); }
NPF(polyint, NPQ(polyint), 1, NPQ(p), NPQ(m), NPQ(k)) { bool p1 = is_p1(a[0]); poly1d_or(&a[0]); arr_t *r = integrated(coefs(a[0]), GIVEN(a[1]) ? mp_obj_get_int(a[1]) : 1, GIVEN(a[2]) ? np_f64(a[2]) : 0); return p1 ? poly1d_new(r) : OBJ(r); }
NPF(polyfit, NPQ(polyfit), 3, NPQ(x), NPQ(y), NPQ(deg), NPQ(rcond), NPQ(full), NPQ(w))
{
    arr_t *x = np_flat(np_array(a[0], -1), T_F64), *y = np_copy_as(np_array(a[1], -1), T_F64), *w = GIVEN(a[5]) ? np_flat(np_array(a[5], -1), T_F64) : NULL;
    int n = mp_obj_get_int(a[2]) + 1, m = x->n;
    if(n < 1) VALUE("expected deg >= 0");
    if(x->nd != 1) TYPE("expected 1D vector for x");
    if(!m) TYPE("expected non-empty vector for x");
    if(y->nd != 1) TYPE("expected 1D array for y");
    if(y->n != m || (w && w->n != m)) TYPE("expected x and y to have same length");
    if(m < n) VALUE("polyfit: %d points are too few for degree %d", m, n - 1);
    /* the powers of x, each column scaled to length 1; then least squares by Householder */
    double *v = m_new(double, m * n + 1), *scale = m_new(double, n + 1), *tau = m_new(double, n + 1);
    for(int j = n - 1; j >= 0; j--) {
        double s = 0;
        for(int i = 0; i < m; i++) { double e = v[i * n + j] = j == n - 1 ? (w ? D(w)[i] : 1) : v[i * n + j + 1] * D(x)[i]; s += e * e; }
        scale[j] = sqrt(s);
        np_tick(m * 2);
    }
    for(int j = 0; j < n; j++) for(int i = 0; i < m; i++) v[i * n + j] /= scale[j] == 0 ? 1 : scale[j];
    if(w) for(int i = 0; i < m; i++) D(y)[i] *= D(w)[i];
    householder(v, m, n, tau);
    reflect(v, m, n, tau, D(y), 1, false);
    arr_t *o = np_new1(T_F64, n);
    for(int i = n - 1; i >= 0; i--) {
        double s = D(y)[i], d = v[i * n + i];
        for(int j = i + 1; j < n; j++) s -= v[i * n + j] * D(o)[j];
        if(fabs(d) < 1e-14) VALUE("polyfit: too few different x values for degree %d", n - 1);
        D(o)[i] = s / d;
    }
    for(int i = 0; i < n; i++) D(o)[i] /= scale[i];
    return OBJ(o);
}

//--- np.poly1d ---------------------------------------------------------------------------------------------------------

typedef struct { mp_obj_base_t base; mp_obj_t c; } p1_t;
extern mp_obj_type_t const np_poly1d_type;
#define P1(o) ((p1_t *)MP_OBJ_TO_PTR(o))
static bool is_p1(mp_obj_t o) { return mp_obj_is_type(o, &np_poly1d_type); }
static void poly1d_or(mp_obj_t *o) { if(is_p1(*o)) *o = P1(*o)->c; }
static mp_obj_t poly1d_new(arr_t *p)
{
    p1_t *o = mp_obj_malloc(p1_t, &np_poly1d_type);
    o->c = OBJ(p->n ? np_copy_as(trimmed(p), -1) : np_copy_as(np_reshape(np_array(MP_OBJ_NEW_SMALL_INT(0), p->dt), 1, (int[]){ 1 }), -1));
    return MP_OBJ_FROM_PTR(o);
}
static mp_obj_t p1_make(mp_obj_type_t const *type, size_t n, size_t kw, mp_obj_t const *v)
{
    (void)type;
    mp_arg_check_num(n, kw, 1, 2, false);
    mp_obj_t p = v[0];
    poly1d_or(&p);
    arr_t *c = coefs(p);
    return poly1d_new(n > 1 && mp_obj_is_true(v[1]) ? from_roots(c) : c);
}
static mp_obj_t p1_call(mp_obj_t self, size_t n, size_t kw, mp_obj_t const *v)
{
    mp_arg_check_num(n, kw, 1, 1, false);
    return np_ret(value_at(ARR(P1(self)->c), v[0]));
}
static void p1_attr(mp_obj_t self, qstr q, mp_obj_t *dest)
{
    if(dest[0] != MP_OBJ_NULL) return;
    arr_t *c = ARR(P1(self)->c);
    if(q == MP_QSTR_c || q == MP_QSTR_coef || q == MP_QSTR_coeffs || q == MP_QSTR_coefficients) dest[0] = P1(self)->c;
    else if(q == MP_QSTR_r || q == MP_QSTR_roots) dest[0] = OBJ(roots(c));
    else if(q == MP_QSTR_o || q == MP_QSTR_order) dest[0] = MP_OBJ_NEW_SMALL_INT(c->n - 1);
    else if(q == MP_QSTR_deriv) { dest[0] = MP_OBJ_FROM_PTR(&npo_polyder); dest[1] = self; }
    else if(q == MP_QSTR_integ) { dest[0] = MP_OBJ_FROM_PTR(&npo_polyint); dest[1] = self; }
}
static mp_obj_t p1_subscr(mp_obj_t self, mp_obj_t i, mp_obj_t value)
{
    arr_t *c = ARR(P1(self)->c);
    int k = mp_obj_get_int(i);
    if(value != MP_OBJ_SENTINEL) return MP_OBJ_NULL;
    return k < 0 || k >= c->n ? MP_OBJ_NEW_SMALL_INT(0) : np_get(c->dt, c->p + (c->n - 1 - k) * c->st[0]);
}
static mp_obj_t p1_binary(mp_binary_op_t op, mp_obj_t l, mp_obj_t r)
{
    if(op >= MP_BINARY_OP_REVERSE_OR && op <= MP_BINARY_OP_REVERSE_POWER) { mp_obj_t t = l; l = r; r = t; op += MP_BINARY_OP_OR - MP_BINARY_OP_REVERSE_OR; }
    mp_obj_t a[2] = { l, r };
    poly1d_or(&a[0]);
    poly1d_or(&a[1]);
    if(op == MP_BINARY_OP_POWER) {
        int n = mp_obj_get_int(r);
        arr_t *o = np_copy_as(coefs(MP_OBJ_NEW_SMALL_INT(1)), ARR(a[0])->dt);
        if(n < 0) VALUE("Power to non-negative integers only.");
        while(n-- > 0) o = convolve(o, ARR(a[0]));
        return poly1d_new(o);
    }
    if(!IS_ARR(a[1]) && np_scalar_dt(a[1]) < 0) return MP_OBJ_NULL;
    arr_t *x = coefs(a[0]), *y = coefs(a[1]);
    switch(op) {
    case MP_BINARY_OP_ADD: return poly1d_new(poly_add(x, y, B_ADD));
    case MP_BINARY_OP_SUBTRACT: return poly1d_new(poly_add(x, y, B_SUB));
    case MP_BINARY_OP_MULTIPLY: return poly1d_new(convolve(x, y));
    case MP_BINARY_OP_TRUE_DIVIDE: {
        arr_t *q, *s;
        if(np_scalar_dt(r) >= 0) return poly1d_new(np_bin(B_DIV, x, y));
        divided(x, y, &q, &s);
        return np_tuple(2, poly1d_new(q), poly1d_new(s));
    }
    case MP_BINARY_OP_EQUAL: return mp_obj_new_bool(x->n == y->n && np_nonzero1(np_bin(B_NE, x, y))->n == 0);
    default: return MP_OBJ_NULL;
    }
}
static mp_obj_t p1_unary(mp_unary_op_t op, mp_obj_t self)
{
    return op == MP_UNARY_OP_NEGATIVE ? poly1d_new(np_un(U_NEG, ARR(P1(self)->c))) : op == MP_UNARY_OP_LEN ? MP_OBJ_NEW_SMALL_INT(ARR(P1(self)->c)->n - 1) : MP_OBJ_NULL;
}
/* as numpy writes it: the powers in a line above
      2
   1 x + 2 x + 3 */
static void p1_print(mp_print_t const *print, mp_obj_t self, mp_print_kind_t kind)
{
    arr_t *c = np_flat(ARR(P1(self)->c), ARR(P1(self)->c)->dt == T_C128 ? T_C128 : T_F64);
    if(kind == PRINT_REPR || c->dt == T_C128) { mp_print_str(print, "poly1d("); vstr_t v; mp_print_t pr; vstr_init_print(&v, 64, &pr); np_print(&pr, P1(self)->c, PRINT_REPR); mp_print_strn(print, v.buf + 6, v.len - 6, 0, 0, 0); return; }
    vstr_t up, down;
    vstr_init(&up, 40);
    vstr_init(&down, 40);
    vstr_add_char(&up, ' ');
    int n = c->n - 1;
    size_t from = 0;
    bool any = false;
    for(int i = 0; i <= n; i++) {
        double x = D(c)[i];
        int p = n - i;
        char t[32], e[12];
        if(x == 0 && !(p == 0 && !any)) continue;
        snprintf(t, sizeof t, "%.4g", any ? fabs(x) : x);
        if(any) vstr_add_str(&down, x < 0 ? " - " : " + ");
        if(p == 0 || strcmp(t, "1") || !any) vstr_add_str(&down, t);
        if(p) { if(strcmp(t, "1") || !any) vstr_add_char(&down, ' '); vstr_add_char(&down, 'x'); }
        if(p > 1) {
            int k = snprintf(e, sizeof e, "%d", p);
            for(size_t j = from + 1; j < down.len; j++) vstr_add_char(&up, ' ');       /* (numpy's own places: over the gap behind x) */
            vstr_add_str(&up, e);
            while(--k) vstr_add_char(&down, ' ');
            from = down.len;
        }
        any = true;
    }
    mp_print_strn(print, up.buf, up.len, 0, 0, 0);
    mp_print_str(print, "\n");
    mp_print_strn(print, down.buf, down.len, 0, 0, 0);
}
MP_DEFINE_CONST_OBJ_TYPE(np_poly1d_type, MP_QSTR_poly1d, MP_TYPE_FLAG_NONE, make_new, p1_make, print, p1_print, call, p1_call, attr, p1_attr, subscr, p1_subscr, binary_op, p1_binary, unary_op, p1_unary);
