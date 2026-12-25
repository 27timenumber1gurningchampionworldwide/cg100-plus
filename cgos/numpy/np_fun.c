/* CG100+ (V210NUMPY): numpy's functions that make arrays, put them together, take them apart, sort and search (np.h) */
#include "np.h"

#define D(a) ((double *)(a)->p)
#define I(a) ((i64 *)(a)->p)
#define A0 np_array(a[0], -1)
#define INT(o, or_) (GIVEN(o) ? (int)np_i64(o) : (or_))

//--- made from nothing -----------------------------------------------------------------------------------

NPF(array, NPQ(array), 1, NPQ(object), NPQ(dtype), NPQ(copy), NPQ(ndmin))
{
    arr_t *r = np_array(a[0], DT(a[1]));
    if(IS_ARR(a[0]) && r == ARR(a[0]) && YES(a[2], true)) r = np_copy_as(r, -1);
    int d = INT(a[3], 0), sh[ND];
    if(d > ND) VALUE("arrays have at most %d dimensions here", ND);
    if(r->nd < d) { for(int i = 0; i < d; i++) sh[i] = i < d - r->nd ? 1 : r->sh[i - d + r->nd]; r = np_reshape(r, d, sh); }
    return OBJ(r);
}
NPF(asarray, NPQ(asarray), 1, NPQ(a), NPQ(dtype)) { return OBJ(np_array(a[0], DT(a[1]))); }
NPF(copy, NPQ(copy), 1, NPQ(a)) { return OBJ(np_copy_as(A0, -1)); }
static arr_t *full(mp_obj_t shape, int dt, mp_obj_t v)
{
    int sh[ND], nd = np_shape_arg(shape, sh);
    for(int i = 0; i < nd; i++) if(sh[i] < 0) VALUE("negative dimensions are not allowed");
    arr_t *r = np_new(dt, nd, sh);
    if(v == MP_OBJ_NULL) memset(r->p, 0, (size_t)r->n * np_size[dt]);
    else np_put(r, np_array(v, np_scalar_dt(v) < 0 ? -1 : dt));
    np_tick(r->n);
    return r;
}
#define ONE MP_OBJ_NEW_SMALL_INT(1)
#define OR(o, dt_) (GIVEN(o) ? np_dt_of(o) : (dt_))
NPF(zeros, NPQ(zeros), 1, NPQ(shape), NPQ(dtype)) { return OBJ(full(a[0], OR(a[1], T_F64), MP_OBJ_NULL)); }
NPF(ones, NPQ(ones), 1, NPQ(shape), NPQ(dtype)) { return OBJ(full(a[0], OR(a[1], T_F64), ONE)); }
NPF(full, NPQ(full), 2, NPQ(shape), NPQ(fill_value), NPQ(dtype)) { arr_t *v = np_array(a[1], -1); return OBJ(full(a[0], OR(a[2], v->dt), a[1])); }
static mp_obj_t like(mp_obj_t o, mp_obj_t dtype, mp_obj_t v)
{
    arr_t *x = np_array(o, -1), *r = np_like(x, OR(dtype, x->dt));
    if(v == MP_OBJ_NULL) memset(r->p, 0, (size_t)r->n * np_size[r->dt]);
    else np_put(r, np_array(v, np_scalar_dt(v) < 0 ? -1 : r->dt));
    return OBJ(r);
}
NPF(zeros_like, NPQ(zeros_like), 1, NPQ(a), NPQ(dtype)) { return like(a[0], a[1], MP_OBJ_NULL); }
NPF(ones_like, NPQ(ones_like), 1, NPQ(a), NPQ(dtype)) { return like(a[0], a[1], ONE); }
NPF(full_like, NPQ(full_like), 2, NPQ(a), NPQ(fill_value), NPQ(dtype)) { return like(a[0], a[2], a[1]); }
NPF(eye, NPQ(eye), 1, NPQ(N), NPQ(M), NPQ(k), NPQ(dtype))
{
    int n = np_len(a[0]), m = GIVEN(a[1]) ? np_len(a[1]) : n, k = INT(a[2], 0);
    arr_t *r = np_new2(OR(a[3], T_F64), n, m);
    memset(r->p, 0, (size_t)r->n * np_size[r->dt]);
    for(int i = 0; i < n; i++) if(i + k >= 0 && i + k < m) np_set(r->dt, r->p + i * r->st[0] + (i + k) * r->st[1], ONE);
    return OBJ(r);
}
NPF(identity, NPQ(identity), 1, NPQ(n), NPQ(dtype)) { mp_obj_t b[4] = { a[0], MP_OBJ_NULL, MP_OBJ_NULL, a[1] }; return npf_eye(b); }
NPF(arange, NPQ(arange), 1, NPQ(start), NPQ(stop), NPQ(step), NPQ(dtype))
{
    if(!GIVEN(a[1])) { a[1] = a[0]; a[0] = MP_OBJ_NEW_SMALL_INT(0); }
    if(!GIVEN(a[2])) a[2] = ONE;
    int kind = 0;
    for(int i = 0; i < 3; i++) if(np_kind[np_array(a[i], -1)->dt] == K_F) kind = 1;
    int dt = OR(a[3], kind ? T_F64 : T_I64);
    double from = np_f64(a[0]), to = np_f64(a[1]), step = np_f64(a[2]), len = ceil((to - from) / step);
    if(step == 0) np_no(&mp_type_ZeroDivisionError, "division by zero");
    if(!(len < 1e9)) VALUE("Maximum allowed size exceeded");
    int n = len > 0 ? (int)len : 0;
    arr_t *r = np_new1(kind ? T_F64 : T_I64, n);
    if(kind) { double d = (from + step) - from; for(int i = 0; i < n; i++) D(r)[i] = from + i * d; }
    else { i64 f = np_i64(a[0]), s = np_i64(a[2]); for(int i = 0; i < n; i++) I(r)[i] = f + i * s; }
    np_tick(n);
    return OBJ(np_array(OBJ(r), dt));
}
static arr_t *spaced(double from, double to, int n, bool end)
{
    arr_t *r = np_new1(T_F64, n);
    int div = end ? n - 1 : n;
    double d = to - from, step = div > 0 ? d / div : NAN;
    for(int i = 0; i < n; i++) D(r)[i] = div > 0 && step == 0 ? i / (double)div * d + from : i * (div > 0 ? step : d) + from;
    if(end && n > 1) D(r)[n - 1] = to;
    np_tick(n);
    return r;
}
NPF(linspace, NPQ(linspace), 2, NPQ(start), NPQ(stop), NPQ(num), NPQ(endpoint), NPQ(retstep), NPQ(dtype))
{
    int n = GIVEN(a[2]) ? mp_obj_get_int(a[2]) : 50;
    if(n < 0) VALUE("Number of samples, %d, must be non-negative.", n);
    bool end = YES(a[3], true);
    double x = np_f64(a[0]), y = np_f64(a[1]);
    arr_t *r = spaced(x, y, n, end);
    if(GIVEN(a[5])) { int dt = np_dt_of(a[5]); r = np_copy_as(np_kind[dt] == K_I ? np_un(U_FLOOR, r) : r, dt); }
    return YES(a[4], false) ? np_tuple(2, OBJ(r), mp_obj_new_float((y - x) / (end ? n - 1 : n))) : OBJ(r);
}
NPF(logspace, NPQ(logspace), 2, NPQ(start), NPQ(stop), NPQ(num), NPQ(endpoint), NPQ(base))
{
    arr_t *r = spaced(np_f64(a[0]), np_f64(a[1]), GIVEN(a[2]) ? np_len(a[2]) : 50, YES(a[3], true));
    double b = GIVEN(a[4]) ? np_f64(a[4]) : 10;
    for(int i = 0; i < r->n; i++) D(r)[i] = pow(b, D(r)[i]);
    np_tick(r->n * 8);
    return OBJ(r);
}
NPF(geomspace, NPQ(geomspace), 2, NPQ(start), NPQ(stop), NPQ(num), NPQ(endpoint))
{
    double x = np_f64(a[0]), y = np_f64(a[1]);
    if(x == 0 || y == 0) VALUE("Geometric sequence cannot include zero");
    if((x < 0) != (y < 0)) VALUE("geomspace: start and stop need the same sign");
    double s = x < 0 ? -1 : 1;
    bool end = YES(a[3], true);
    arr_t *r = spaced(log10(fabs(x)), log10(fabs(y)), GIVEN(a[2]) ? np_len(a[2]) : 50, end);
    for(int i = 0; i < r->n; i++) D(r)[i] = i == 0 ? x : end && i == r->n - 1 ? y : s * pow(10, D(r)[i]);
    return OBJ(r);
}
NPF(fromfunction, NPQ(fromfunction), 2, NPQ(function), NPQ(shape), NPQ(dtype))
{
    int sh[ND], nd = np_shape_arg(a[1], sh), dt = OR(a[2], T_F64);
    mp_obj_t v[ND];
    for(int d = 0; d < nd; d++) {
        arr_t *x = np_new1(T_I64, sh[d]);
        int one[ND] = { 1, 1, 1, 1 };
        for(int i = 0; i < sh[d]; i++) I(x)[i] = i;
        one[d] = sh[d];
        v[d] = OBJ(np_copy_as(np_stretch(np_reshape(x, nd, one), nd, sh), dt));
    }
    return mp_call_function_n_kw(a[0], nd, 0, v);
}
static mp_obj_t mesh(mp_obj_t *v, int n, bool ij)
{
    mp_obj_t o[ND];
    int sh[ND];
    arr_t *x[ND];
    if(n > ND) VALUE("arrays have at most %d dimensions here", ND);
    for(int i = 0; i < n; i++) { x[i] = np_array(v[i], -1); x[i] = np_reshape(x[i], 1, (int[]){ x[i]->n }); }
    for(int i = 0; i < n; i++) sh[!ij && i < 2 && n > 1 ? 1 - i : i] = x[i]->n;
    for(int i = 0; i < n; i++) {
        int one[ND] = { 1, 1, 1, 1 };
        one[!ij && i < 2 && n > 1 ? 1 - i : i] = x[i]->n;
        o[i] = OBJ(np_copy_as(np_stretch(np_reshape(x[i], n, one), n, sh), -1));
    }
    return mp_obj_new_tuple(n, o);
}
static mp_obj_t meshgrid_(size_t n, mp_obj_t const *v, mp_map_t *kw)
{
    bool ij = false;
    for(size_t i = 0; i < kw->alloc; i++) if(mp_map_slot_is_filled(kw, i)) {
        if(kw->table[i].key != MP_OBJ_NEW_QSTR(MP_QSTR_indexing)) TYPE("meshgrid() got an unexpected keyword argument");
        ij = !strcmp(mp_obj_str_get_str(kw->table[i].value), "ij");
    }
    return mesh((mp_obj_t *)v, (int)n, ij);
}
MP_DEFINE_CONST_FUN_OBJ_KW(np_meshgrid_obj, 1, meshgrid_);
static mp_obj_t ix_(size_t n, mp_obj_t const *v)
{
    mp_obj_t o[ND];
    if(n > ND) VALUE("arrays have at most %d dimensions here", ND);
    for(size_t i = 0; i < n; i++) {
        arr_t *x = np_array(v[i], -1);
        int one[ND] = { 1, 1, 1, 1 };
        if(x->dt == T_BOOL) x = np_nonzero1(x);
        one[i] = x->n;
        o[i] = OBJ(np_reshape(x, (int)n, one));
    }
    return mp_obj_new_tuple(n, o);
}
MP_DEFINE_CONST_FUN_OBJ_VAR(np_ix_obj, 1, ix_);

//--- the shape ----------------------------------------------------------------------------------------------

NPF(reshape, NPQ(reshape), 2, NPQ(a), NPQ(shape)) { int sh[ND], nd = np_shape_arg(a[1], sh); return OBJ(np_reshape(A0, nd, sh)); }
/* a.reshape(2, 3) or a.reshape((2, 3)); a.transpose(1, 0) */
static mp_obj_t m_reshape(size_t n, mp_obj_t const *v)
{
    mp_obj_t a[2] = { v[0], n == 2 ? v[1] : mp_obj_new_tuple(n - 1, v + 1) };
    return npf_reshape(a);
}
MP_DEFINE_CONST_FUN_OBJ_VAR(np_m_reshape_obj, 2, m_reshape);
static arr_t *transposed(arr_t *x, mp_obj_t axes)
{
    arr_t *r = np_view(x);
    int p[ND], nd = x->nd, seen = 0;
    if(GIVEN(axes)) {
        if(np_shape_arg(axes, p) != nd) VALUE("axes don't match array");
        for(int i = 0; i < nd; i++) { if(p[i] < 0) p[i] += nd; if(p[i] < 0 || p[i] >= nd || seen >> p[i] & 1) VALUE("axes don't match array"); seen |= 1 << p[i]; }
    }
    else for(int i = 0; i < nd; i++) p[i] = nd - 1 - i;
    for(int i = 0; i < nd; i++) { r->sh[i] = x->sh[p[i]]; r->st[i] = x->st[p[i]]; }
    return r;
}
NPF(transpose, NPQ(transpose), 1, NPQ(a), NPQ(axes)) { return OBJ(transposed(A0, a[1])); }
static mp_obj_t m_transpose(size_t n, mp_obj_t const *v) { return OBJ(transposed(ARR(v[0]), n == 1 ? MP_OBJ_NULL : n == 2 && !mp_obj_is_int(v[1]) ? v[1] : mp_obj_new_tuple(n - 1, v + 1))); }
MP_DEFINE_CONST_FUN_OBJ_VAR(np_m_transpose_obj, 1, m_transpose);
NPF(ravel, NPQ(ravel), 1, NPQ(a)) { arr_t *x = A0; return OBJ(np_reshape(x, 1, (int[]){ x->n })); }
NPF(flatten, NPQ(flatten), 1, NPQ(a)) { arr_t *x = np_copy_as(A0, -1); return OBJ(np_reshape(x, 1, (int[]){ x->n })); }
NPF(squeeze, NPQ(squeeze), 1, NPQ(a), NPQ(axis))
{
    arr_t *x = A0, *r = np_view(x);
    int ax = GIVEN(a[1]) ? np_axis(a[1], x->nd) : -1;
    if(ax >= 0 && x->sh[ax] != 1) VALUE("cannot select an axis to squeeze out which has size not equal to one");
    r->nd = 0;
    for(int i = 0; i < x->nd; i++) if(ax >= 0 ? i != ax : x->sh[i] != 1) { r->sh[r->nd] = x->sh[i]; r->st[r->nd++] = x->st[i]; }
    return OBJ(r);
}
static arr_t *with_axis(arr_t *x, int ax)
{
    if(x->nd >= ND) VALUE("arrays have at most %d dimensions here", ND);
    arr_t *r = np_view(x);
    for(int i = x->nd; i > ax; i--) { r->sh[i] = r->sh[i - 1]; r->st[i] = r->st[i - 1]; }
    r->sh[ax] = 1;
    r->st[ax] = 0;
    r->nd++;
    return r;
}
NPF(expand_dims, NPQ(expand_dims), 2, NPQ(a), NPQ(axis)) { arr_t *x = A0; return OBJ(with_axis(x, np_axis(a[1], x->nd + 1))); }
NPF(swapaxes, NPQ(swapaxes), 3, NPQ(a), NPQ(axis1), NPQ(axis2)) { arr_t *x = A0; return OBJ(np_swap(x, np_axis(a[1], x->nd), np_axis(a[2], x->nd))); }
NPF(moveaxis, NPQ(moveaxis), 3, NPQ(a), NPQ(source), NPQ(destination))
{
    arr_t *r = np_view(A0);
    int s = np_axis(a[1], r->nd), d = np_axis(a[2], r->nd);
    for(; s < d; s++) r = np_swap(r, s, s + 1);
    for(; s > d; s--) r = np_swap(r, s, s - 1);
    return OBJ(r);
}
NPF(broadcast_to, NPQ(broadcast_to), 2, NPQ(array), NPQ(shape)) { int sh[ND], nd = np_shape_arg(a[1], sh); return OBJ(np_copy_as(np_stretch(A0, nd, sh), -1)); }
static arr_t *atleast(arr_t *x, int nd)
{
    if(x->nd >= nd) return x;
    if(!x->nd) return np_reshape(x, nd, (int[]){ 1, 1, 1 });
    return with_axis(x, 0);
}
NPF(atleast_1d, NPQ(atleast_1d), 1, NPQ(a)) { return OBJ(atleast(A0, 1)); }
NPF(atleast_2d, NPQ(atleast_2d), 1, NPQ(a)) { return OBJ(atleast(A0, 2)); }
static arr_t *flipped(arr_t *x, int ax)
{
    arr_t *r = np_view(x);
    if(r->sh[ax]) r->p += (r->sh[ax] - 1) * r->st[ax];
    r->st[ax] = -r->st[ax];
    return r;
}
NPF(flip, NPQ(flip), 1, NPQ(m), NPQ(axis))
{
    arr_t *x = A0;
    if(GIVEN(a[1])) return OBJ(flipped(x, np_axis(a[1], x->nd)));
    for(int i = 0; i < x->nd; i++) x = flipped(x, i);
    return OBJ(x);
}
static arr_t *need2(arr_t *x) { if(x->nd < 2) VALUE("Input must be >= 2-d."); return x; }
NPF(fliplr, NPQ(fliplr), 1, NPQ(m)) { return OBJ(flipped(need2(A0), 1)); }
NPF(flipud, NPQ(flipud), 1, NPQ(m)) { return OBJ(flipped(atleast(A0, 1), 0)); }
NPF(rot90, NPQ(rot90), 1, NPQ(m), NPQ(k))
{
    arr_t *x = need2(A0);
    int k = INT(a[1], 1) & 3;
    return OBJ(k == 0 ? x : k == 1 ? flipped(np_swap(x, 0, 1), 0) : k == 2 ? flipped(flipped(x, 0), 1) : flipped(np_swap(x, 0, 1), 1));
}

//--- together and apart ------------------------------------------------------------------------------------------

static mp_obj_t *listed(mp_obj_t o, int *n)
{
    size_t m;
    mp_obj_t *v;
    if(IS_ARR(o)) {
        arr_t *x = ARR(o);
        if(!x->nd) TYPE("a list of arrays is needed");
        v = m_new(mp_obj_t, x->sh[0] + 1);
        for(int i = 0; i < x->sh[0]; i++) v[i] = OBJ(np_at(x, 0, i));
        *n = x->sh[0];
        return v;
    }
    if(np_scalar_dt(o) >= 0) TYPE("a list of arrays is needed: put them in [ ]");
    if(!mp_obj_is_type(o, &mp_type_list) && !mp_obj_is_type(o, &mp_type_tuple)) o = mp_call_function_1(MP_OBJ_FROM_PTR(&mp_type_list), o);
    mp_obj_get_array(o, &m, &v);
    mp_obj_t *c = m_new(mp_obj_t, m + 1);
    for(size_t i = 0; i < m; i++) c[i] = OBJ(np_array(v[i], -1));
    *n = (int)m;
    return c;
}
static arr_t *join(mp_obj_t *v, int n, int ax)
{
    if(!n) VALUE("need at least one array to concatenate");
    arr_t *f = ARR(v[0]);
    if(!f->nd) VALUE("zero-dimensional arrays cannot be concatenated");
    if(ax < 0) ax += f->nd;
    if(ax < 0 || ax >= f->nd) VALUE("axis %d is out of bounds for array of dimension %d", ax, f->nd);
    int sh[ND], dt = f->dt;
    memcpy(sh, f->sh, sizeof sh);
    for(int i = 1; i < n; i++) {
        arr_t *x = ARR(v[i]);
        if(x->nd != f->nd) VALUE("all the input arrays must have same number of dimensions, but the array at index 0 has %d dimension(s) and the array at index %d has %d dimension(s)", f->nd, i, x->nd);
        for(int d = 0; d < f->nd; d++) if(d != ax && x->sh[d] != sh[d])
            VALUE("all the input array dimensions except for the concatenation axis must match exactly, but along dimension %d, the array at index 0 has size %d and the array at index %d has size %d", d, sh[d], i, x->sh[d]);
        sh[ax] += x->sh[ax];
        dt = np_promote(dt, x->dt);
    }
    arr_t *r = np_new(dt, f->nd, sh), *part = np_view(r);
    for(int i = 0; i < n; i++) {
        arr_t *x = ARR(v[i]);
        part->sh[ax] = x->sh[ax];
        part->n = x->n;
        if(x->n) np_put(part, x);
        part->p += x->sh[ax] * r->st[ax];
    }
    return r;
}
NPF(concatenate, NPQ(concatenate), 1, NPQ(arrays), NPQ(axis))
{
    int n;
    mp_obj_t *v = listed(a[0], &n);
    if(a[1] == mp_const_none) for(int i = 0; i < n; i++) v[i] = OBJ(np_reshape(ARR(v[i]), 1, (int[]){ ARR(v[i])->n }));
    return OBJ(join(v, n, INT(a[1], 0)));
}
static mp_obj_t stacked(mp_obj_t o, int ax)
{
    int n;
    mp_obj_t *v = listed(o, &n);
    if(!n) VALUE("need at least one array to stack");
    int nd = ARR(v[0])->nd + 1;
    if(ax < -nd || ax >= nd) VALUE("axis %d is out of bounds for array of dimension %d", ax, nd);
    if(ax < 0) ax += nd;
    for(int i = 0; i < n; i++) {
        if(ARR(v[i])->nd != nd - 1 || memcmp(ARR(v[i])->sh, ARR(v[0])->sh, (nd - 1) * sizeof(int))) VALUE("all input arrays must have the same shape");
        if(i) continue;
    }
    mp_obj_t first = v[0];
    (void)first;
    for(int i = 0; i < n; i++) v[i] = OBJ(with_axis(ARR(v[i]), ax));
    return OBJ(join(v, n, ax));
}
NPF(stack, NPQ(stack), 1, NPQ(arrays), NPQ(axis)) { return stacked(a[0], INT(a[1], 0)); }
NPF(vstack, NPQ(vstack), 1, NPQ(tup)) { int n; mp_obj_t *v = listed(a[0], &n); for(int i = 0; i < n; i++) v[i] = OBJ(atleast(ARR(v[i]), 2)); return OBJ(join(v, n, 0)); }
NPF(hstack, NPQ(hstack), 1, NPQ(tup)) { int n; mp_obj_t *v = listed(a[0], &n); for(int i = 0; i < n; i++) v[i] = OBJ(atleast(ARR(v[i]), 1)); return OBJ(join(v, n, n && ARR(v[0])->nd > 1)); }
NPF(column_stack, NPQ(column_stack), 1, NPQ(tup))
{
    int n;
    mp_obj_t *v = listed(a[0], &n);
    for(int i = 0; i < n; i++) { arr_t *x = atleast(ARR(v[i]), 1); v[i] = OBJ(x->nd == 1 ? with_axis(x, 1) : x); }
    return OBJ(join(v, n, 1));
}
NPF(append, NPQ(append), 2, NPQ(arr), NPQ(values), NPQ(axis))
{
    mp_obj_t v[2] = { OBJ(A0), OBJ(np_array(a[1], -1)) };
    if(!GIVEN(a[2])) for(int i = 0; i < 2; i++) v[i] = OBJ(np_reshape(ARR(v[i]), 1, (int[]){ ARR(v[i])->n }));
    return OBJ(join(v, 2, INT(a[2], 0)));
}
/* v: a without the lines from i on, n of them, as a view */
static arr_t *lines_of(arr_t *x, int ax, int i, int n) { arr_t *v = np_view(x); v->p += i * x->st[ax]; v->sh[ax] = n; v->n = 1; for(int d = 0; d < v->nd; d++) v->n *= v->sh[d]; return v; }
/* np.take: the lines of a list along an axis */
static arr_t *take(arr_t *x, arr_t *at, int ax)
{
    at = np_flat(at, T_I64);
    int sh[ND], n = x->sh[ax];
    memcpy(sh, x->sh, sizeof sh);
    sh[ax] = at->n;
    arr_t *r = np_new(x->dt, x->nd, sh);
    for(int i = 0; i < at->n; i++) {
        i64 k = I(at)[i];
        if(k < -n || k >= n) np_no(&mp_type_IndexError, "index %d is out of bounds for axis %d with size %d", (int)k, ax, n);
        np_put(lines_of(r, ax, i, 1), lines_of(x, ax, (int)(k < 0 ? k + n : k), 1));
    }
    return r;
}
static arr_t *flat_or(arr_t *x, mp_obj_t axis, int *ax)
{
    if(!GIVEN(axis)) { *ax = 0; return np_reshape(x, 1, (int[]){ x->n }); }
    *ax = np_axis(axis, x->nd);
    return x;
}
NPF(take, NPQ(take), 2, NPQ(a), NPQ(indices), NPQ(axis)) { int ax; arr_t *x = flat_or(A0, a[2], &ax), *at = np_array(a[1], -1); arr_t *r = take(x, np_reshape(at, 1, (int[]){ at->n }), ax); return at->nd ? OBJ(r) : np_ret(np_at(r, ax, 0)); }
/* the places an index names (a number, a list, a slice) as marks */
static uint8_t *marked(mp_obj_t o, int n, int most)
{
    uint8_t *m = m_new0(uint8_t, most + 1);
    if(mp_obj_is_type(o, &mp_type_slice)) {
        mp_bound_slice_t s;
        mp_obj_slice_indices(o, n, &s);
        for(mp_int_t i = s.start; s.step > 0 ? i < s.stop : i > s.stop; i += s.step) m[i] = 1;
        return m;
    }
    arr_t *at = np_array(o, -1);
    if(at->dt == T_BOOL) at = np_nonzero1(at);
    at = np_flat(at, T_I64);
    for(int i = 0; i < at->n; i++) {
        i64 k = I(at)[i];
        if(k < -n || k >= most) np_no(&mp_type_IndexError, "index %d is out of bounds for axis 0 with size %d", (int)k, n);
        m[k < 0 ? k + n : k] = 1;
    }
    return m;
}
NPF(delete, NPQ(delete), 2, NPQ(arr), NPQ(obj), NPQ(axis))
{
    int ax, k = 0;
    arr_t *x = flat_or(A0, a[2], &ax);
    int n = x->sh[ax];
    uint8_t *m = marked(a[1], n, n);
    arr_t *at = np_new1(T_I64, n);
    for(int i = 0; i < n; i++) if(!m[i]) I(at)[k++] = i;
    at->n = at->sh[0] = k;
    return OBJ(take(x, at, ax));
}
NPF(insert, NPQ(insert), 3, NPQ(arr), NPQ(obj), NPQ(values), NPQ(axis))
{
    int ax;
    arr_t *x = flat_or(A0, a[3], &ax), *v = np_array(a[2], -1), *at = np_flat(np_array(a[1], -1), T_I64);
    int n = x->sh[ax], sh[ND], many = at->n;
    bool one = !at->nd;
    if(one && x->nd == 1) many = v->n;
    int *where = m_new(int, many + 1), *order = m_new(int, many + 1);
    i64 *w = m_new(i64, many + 1);
    for(int i = 0; i < many; i++) {
        i64 k = I(at)[one ? 0 : i];
        if(k < -n || k > n) np_no(&mp_type_IndexError, "index %d is out of bounds for axis %d with size %d", (int)k, ax, n);
        w[i] = k < 0 ? k + n : k;
    }
    np_sort_line(K_I, w, many, order);
    for(int i = 0; i < many; i++) where[order[i]] = (int)w[order[i]] + i;
    memcpy(sh, x->sh, sizeof sh);
    sh[ax] = many;
    if(v->nd && v->nd < x->nd && !one) v = with_axis(v, v->nd);
    v = np_stretch(v, x->nd, sh);
    sh[ax] = n + many;
    arr_t *r = np_new(x->dt, x->nd, sh);
    uint8_t *m = m_new0(uint8_t, n + many + 1);
    for(int i = 0; i < many; i++) { m[where[i]] = 1; np_put(lines_of(r, ax, where[i], 1), lines_of(v, ax, i, 1)); }
    for(int i = 0, k = 0; i < n + many; i++) if(!m[i]) np_put(lines_of(r, ax, i, 1), lines_of(x, ax, k++, 1));
    return OBJ(r);
}
static mp_obj_t split(arr_t *x, mp_obj_t by, int ax, bool even)
{
    if(ax < 0) ax += x->nd;
    if(ax < 0 || ax >= x->nd) VALUE("axis %d is out of bounds for array of dimension %d", ax, x->nd);
    int n = x->sh[ax], from = 0;
    mp_obj_t l = mp_obj_new_list(0, NULL);
    if(np_scalar_dt(by) >= 0) {
        int k = mp_obj_get_int(by);
        if(k <= 0) VALUE("number sections must be larger than 0.");
        if(even && n % k) VALUE("array split does not result in an equal division");
        for(int i = 0; i < k; i++) { int m = n / k + (i < n % k); mp_obj_list_append(l, OBJ(lines_of(x, ax, from, m))); from += m; }
        return l;
    }
    arr_t *at = np_flat(np_array(by, -1), T_I64);
    for(int i = 0; i <= at->n; i++) {
        i64 to = i < at->n ? I(at)[i] : n;
        if(to < 0) to = to + n < 0 ? 0 : to + n;
        if(to > n) to = n;
        mp_obj_list_append(l, OBJ(lines_of(x, ax, from, to > from ? (int)to - from : 0)));
        from = (int)to;
    }
    return l;
}
NPF(split, NPQ(split), 2, NPQ(ary), NPQ(indices_or_sections), NPQ(axis)) { return split(A0, a[1], INT(a[2], 0), true); }
NPF(array_split, NPQ(array_split), 2, NPQ(ary), NPQ(indices_or_sections), NPQ(axis)) { return split(A0, a[1], INT(a[2], 0), false); }
NPF(hsplit, NPQ(hsplit), 2, NPQ(ary), NPQ(indices_or_sections)) { arr_t *x = A0; return split(x, a[1], x->nd > 1, true); }
NPF(vsplit, NPQ(vsplit), 2, NPQ(ary), NPQ(indices_or_sections)) { return split(need2(A0), a[1], 0, true); }
NPF(tile, NPQ(tile), 2, NPQ(A), NPQ(reps))
{
    arr_t *x = A0;
    int r[ND] = { 1, 1, 1, 1 }, k = np_shape_arg(a[1], r);
    for(; k < x->nd; k++) { memmove(r + 1, r, k * sizeof *r); r[0] = 1; }
    while(x->nd < k) x = with_axis(x, 0);
    for(int d = k - 1; d >= 0; d--) if(r[d] != 1 || d == 0) {
        mp_obj_t *v = m_new(mp_obj_t, r[d] + 1);
        for(int i = 0; i < r[d]; i++) v[i] = OBJ(x);
        x = r[d] > 0 ? join(v, r[d], d) : lines_of(np_copy_as(x, -1), d, 0, 0);
    }
    return OBJ(x);
}
NPF(repeat, NPQ(repeat), 2, NPQ(a), NPQ(repeats), NPQ(axis))
{
    int ax, sum = 0, k = 0;
    arr_t *x = flat_or(A0, a[2], &ax), *r = np_array(a[1], T_I64);
    int n = x->sh[ax];
    r = np_flat(np_stretch(r, 1, (int[]){ n }), T_I64);
    for(int i = 0; i < n; i++) { if(I(r)[i] < 0) VALUE("repeats may not contain negative values."); sum += (int)I(r)[i]; }
    arr_t *at = np_new1(T_I64, sum);
    for(int i = 0; i < n; i++) for(int j = 0; j < I(r)[i]; j++) I(at)[k++] = i;
    return OBJ(take(x, at, ax));
}
NPF(roll, NPQ(roll), 2, NPQ(a), NPQ(shift), NPQ(axis))
{
    int ax;
    arr_t *y = A0, *x = flat_or(y, a[2], &ax), *r = np_like(x, x->dt);
    int n = x->sh[ax], s = n ? mp_obj_get_int(a[1]) % n : 0;
    if(s < 0) s += n;
    if(n - s) np_put(lines_of(r, ax, s, n - s), lines_of(x, ax, 0, n - s));
    if(s) np_put(lines_of(r, ax, 0, s), lines_of(x, ax, n - s, s));
    return OBJ(np_reshape(r, y->nd, y->sh));
}
static arr_t *diagonal(arr_t *x, int k)
{
    if(need2(x)->nd > 2) VALUE("diagonal: two dimensions only");
    arr_t *v = np_view(x);
    int r = k < 0 ? -k : 0, c = k > 0 ? k : 0, n = x->sh[0] - r < x->sh[1] - c ? x->sh[0] - r : x->sh[1] - c;
    v->nd = 1;
    v->n = v->sh[0] = n > 0 ? n : 0;
    if(n > 0) v->p += r * x->st[0] + c * x->st[1];
    v->st[0] = x->st[0] + x->st[1];
    return v;
}
NPF(diag, NPQ(diag), 1, NPQ(v), NPQ(k))
{
    arr_t *x = A0;
    int k = INT(a[1], 0);
    if(x->nd != 1) return OBJ(np_copy_as(diagonal(x, k), -1));
    int n = x->n + abs(k);
    arr_t *r = np_new2(x->dt, n, n);
    memset(r->p, 0, (size_t)r->n * np_size[r->dt]);
    np_put(diagonal(r, k), x);
    return OBJ(r);
}
NPF(diagonal, NPQ(diagonal), 1, NPQ(a), NPQ(offset)) { return OBJ(np_copy_as(diagonal(A0, INT(a[1], 0)), -1)); }
NPF(trace, NPQ(trace), 1, NPQ(a), NPQ(offset)) { NPX(sum); mp_obj_t q[4] = { OBJ(diagonal(A0, INT(a[1], 0))) }; return npo_sum.fn(q); }
static arr_t *triangle(arr_t *x, int k, bool up)
{
    arr_t *r = np_copy_as(need2(x), -1);
    if(r->nd > 2) VALUE("triu, tril: two dimensions only");
    for(int i = 0; i < r->sh[0]; i++) for(int j = 0; j < r->sh[1]; j++) if(up ? j < i + k : j > i + k) memset(r->p + i * r->st[0] + j * r->st[1], 0, np_size[r->dt]);
    return r;
}
NPF(triu, NPQ(triu), 1, NPQ(m), NPQ(k)) { return OBJ(triangle(A0, INT(a[1], 0), true)); }
NPF(tril, NPQ(tril), 1, NPQ(m), NPQ(k)) { return OBJ(triangle(A0, INT(a[1], 0), false)); }
NPF(vander, NPQ(vander), 1, NPQ(x), NPQ(N), NPQ(increasing))
{
    arr_t *x = np_flat(A0, -1);
    int n = GIVEN(a[1]) ? np_len(a[1]) : x->n;
    bool up = YES(a[2], false);
    arr_t *r = np_new2(x->dt == T_BOOL ? T_I64 : x->dt, x->n, n);
    for(int j = 0; j < n; j++) np_put(np_at(r, 1, up ? j : n - 1 - j), np_array(np_binary(B_POW, OBJ(x), MP_OBJ_NEW_SMALL_INT(j)), -1));
    return OBJ(r);
}

//--- choosing and searching -----------------------------------------------------------------------------------------

static mp_obj_t nonzero(arr_t *x)
{
    mp_obj_t o[ND];
    arr_t *at = np_nonzero1(x);
    if(!x->nd) VALUE("Calling nonzero on 0d arrays is not allowed.");
    for(int d = 0, after = x->n; d < x->nd; d++) {
        after = x->sh[d] ? after / x->sh[d] : 0;
        arr_t *r = np_new1(T_I64, at->n);
        for(int i = 0; i < at->n; i++) I(r)[i] = I(at)[i] / after % x->sh[d];
        o[d] = OBJ(r);
    }
    return mp_obj_new_tuple(x->nd, o);
}
NPF(nonzero, NPQ(nonzero), 1, NPQ(a)) { return nonzero(A0); }
NPF(flatnonzero, NPQ(flatnonzero), 1, NPQ(a)) { return OBJ(np_nonzero1(A0)); }
NPF(argwhere, NPQ(argwhere), 1, NPQ(a))
{
    arr_t *x = A0;
    mp_obj_tuple_t *t = MP_OBJ_TO_PTR(nonzero(x));
    int n = ARR(t->items[0])->n;
    arr_t *r = np_new2(T_I64, n, x->nd);
    for(int d = 0; d < x->nd; d++) np_put(np_at(r, 1, d), ARR(t->items[d]));
    return OBJ(r);
}
static arr_t *where(arr_t *c, mp_obj_t x, mp_obj_t y)
{
    arr_t *u = np_array(x, -1), *v = np_array(y, -1), t;
    int su = np_scalar_dt(x), sv = np_scalar_dt(y), dt = np_promote(u->dt, v->dt), sh[ND];
    if(su >= 0 && sv < 0 && np_kind[su] <= np_kind[v->dt] && v->dt != T_BOOL) dt = v->dt;
    if(sv >= 0 && su < 0 && np_kind[sv] <= np_kind[u->dt] && u->dt != T_BOOL) dt = u->dt;
    t.nd = np_shapes(u, v, t.sh);
    int nd = np_shapes(c, &t, sh);
    arr_t *r = np_copy_as(np_stretch(v, nd, sh), dt);
    u = np_flat(np_stretch(u, nd, sh), dt);
    c = np_flat(np_stretch(np_array(OBJ(c), T_BOOL), nd, sh), T_BOOL);
    int size = np_size[dt];
    for(int i = 0; i < r->n; i++) if(c->p[i]) memcpy(r->p + (long)i * size, u->p + (long)i * size, size);
    np_tick(r->n);
    return r;
}
NPF(where, NPQ(where), 1, NPQ(condition), NPQ(x), NPQ(y))
{
    if(a[1] == MP_OBJ_NULL && a[2] == MP_OBJ_NULL) return nonzero(A0);
    if(a[1] == MP_OBJ_NULL || a[2] == MP_OBJ_NULL) VALUE("either both or neither of x and y should be given");
    return OBJ(where(A0, a[1], a[2]));
}
NPF(select, NPQ(select), 2, NPQ(condlist), NPQ(choicelist), NPQ(default))
{
    int n, m;
    mp_obj_t *c = listed(a[0], &n), *v = listed(a[1], &m), r = GIVEN(a[2]) ? a[2] : MP_OBJ_NEW_SMALL_INT(0);
    if(n != m) VALUE("list of cases must be same length as list of conditions");
    while(n-- > 0) r = OBJ(where(ARR(c[n]), v[n], r));
    return r;
}
NPF(clip, NPQ(clip), 1, NPQ(a), NPQ(a_min), NPQ(a_max), NPQ(min), NPQ(max))
{
    mp_obj_t lo = GIVEN(a[1]) ? a[1] : a[3], hi = GIVEN(a[2]) ? a[2] : a[4], r = OBJ(np_copy_as(A0, -1));
    if(GIVEN(lo)) r = np_binary(B_MAX, r, lo);
    if(GIVEN(hi)) r = np_binary(B_MIN, r, hi);
    return r;
}
NPF(round, NPQ(round), 1, NPQ(a), NPQ(decimals))
{
    int d = INT(a[1], 0);
    arr_t *x = A0;
    if(np_kind[x->dt] == K_I && d >= 0) return np_ret(np_copy_as(x, x->dt));
    if(!d) return np_unary(U_RINT, OBJ(x));
    mp_obj_t p = mp_obj_new_float(pow(10, abs(d)));
    int over = d > 0 ? B_MUL : B_DIV, back = d > 0 ? B_DIV : B_MUL;
    if(np_kind[x->dt] == K_I) return np_ret(np_copy_as(np_array(np_binary(back, np_unary(U_RINT, np_binary(over, OBJ(x), p)), p), -1), x->dt));
    return np_binary(back, np_unary(U_RINT, np_binary(over, OBJ(x), p)), p);
}
NPF(isclose, NPQ(isclose), 2, NPQ(a), NPQ(b), NPQ(rtol), NPQ(atol), NPQ(equal_nan))
{
    mp_obj_t y = np_unary(U_ABS, a[1]);
    mp_obj_t t = np_binary(B_ADD, np_binary(B_MUL, y, GIVEN(a[2]) ? a[2] : mp_obj_new_float(1e-5)), GIVEN(a[3]) ? a[3] : mp_obj_new_float(1e-8));
    mp_obj_t r = np_binary(B_LOR, np_binary(B_EQ, a[0], a[1]), np_binary(B_LAND, np_unary(U_ISFINITE, y), np_binary(B_LE, np_unary(U_ABS, np_binary(B_SUB, np_unary(U_POS, a[0]), a[1])), t)));
    return YES(a[4], false) ? np_binary(B_LOR, r, np_binary(B_LAND, np_unary(U_ISNAN, a[0]), np_unary(U_ISNAN, a[1]))) : r;
}
static bool all_of(mp_obj_t o) { arr_t *x = np_array(o, -1); return np_nonzero1(x)->n == x->n; }
NPF(allclose, NPQ(allclose), 2, NPQ(a), NPQ(b), NPQ(rtol), NPQ(atol), NPQ(equal_nan)) { return mp_obj_new_bool(all_of(npf_isclose(a))); }
NPF(array_equal, NPQ(array_equal), 2, NPQ(a1), NPQ(a2))
{
    arr_t *x = A0, *y = np_array(a[1], -1);
    return mp_obj_new_bool(x->nd == y->nd && !memcmp(x->sh, y->sh, x->nd * sizeof(int)) && all_of(OBJ(np_bin(B_EQ, x, y))));
}

/* the first place v may go to, in s (n of kind k, sorted): right: the last one */
static bool less(int k, char const *a, char const *b)
{
    if(k == K_I) return *(i64 *)a < *(i64 *)b;
    double x = *(double *)a, y = *(double *)b;
    return x < y || (isnan(y) && !isnan(x));
}
static int place(int k, char const *s, int n, char const *v, bool right)
{
    int lo = 0, hi = n;
    while(lo < hi) { int m = (lo + hi) / 2; if(right ? !less(k, v, s + m * 8) : less(k, s + m * 8, v)) lo = m + 1; else hi = m; }
    return lo;
}
static mp_obj_t search(arr_t *s, arr_t *v, bool right)
{
    int dt = np_promote(np_promote(s->dt, v->dt), T_I64), k = np_kind[dt];
    if(k == K_C) TYPE("this function is not available for complex numbers");
    dt = k == K_I ? T_I64 : T_F64;
    s = np_flat(s, dt);
    arr_t *f = np_flat(v, dt), *r = np_like(v, T_I64);
    for(int i = 0; i < f->n; i++) I(r)[i] = place(k, s->p, s->n, f->p + i * 8, right);
    np_tick(f->n * 8);
    return np_ret(r);
}
NPF(searchsorted, NPQ(searchsorted), 2, NPQ(a), NPQ(v), NPQ(side)) { return search(A0, np_array(a[1], -1), GIVEN(a[2]) && *mp_obj_str_get_str(a[2]) == 'r'); }
NPF(digitize, NPQ(digitize), 2, NPQ(x), NPQ(bins), NPQ(right))
{
    arr_t *b = np_flat(np_array(a[1], -1), T_F64);
    bool right = YES(a[2], false), down = b->n > 1 && D(b)[0] > D(b)[b->n - 1];
    if(!down) return search(b, A0, !right);
    return np_binary(B_SUB, MP_OBJ_NEW_SMALL_INT(b->n), search(flipped(b, 0), A0, right));
}

static arr_t *line_of(mp_obj_t o)       /* its numbers in one row of i64, double or complex */
{
    arr_t *x = np_array(o, -1);
    x = np_flat(x, np_kind[x->dt] == K_I ? T_I64 : np_kind[x->dt] == K_F ? T_F64 : T_C128);
    return np_reshape(x, 1, (int[]){ x->n });
}
NPF(unique, NPQ(unique), 1, NPQ(ar), NPQ(return_index), NPQ(return_inverse), NPQ(return_counts))
{
    arr_t *orig = A0, *x = line_of(OBJ(orig)), *at = np_new1(T_I64, x->n), *inv = np_new1(T_I64, x->n), *cnt = np_new1(T_I64, x->n);
    int *o = m_new(int, x->n + 1), k = 0, size = np_size[x->dt];
    np_sort_line(np_kind[x->dt], x->p, x->n, o);
    for(int i = 0; i < x->n; i++) {
        char *p = x->p + (long)o[i] * size;
        bool same = i > 0 && mp_obj_equal(np_get(x->dt, p), np_get(x->dt, x->p + (long)o[i - 1] * size));
        if(i && x->dt == T_F64 && isnan(*(double *)p) && isnan(D(x)[o[i - 1]])) same = true;
        if(!same) { I(at)[k] = o[i]; I(cnt)[k++] = 0; }
        I(cnt)[k - 1]++;
        I(inv)[o[i]] = k - 1;
    }
    np_tick(x->n * 8);
    at->n = at->sh[0] = cnt->n = cnt->sh[0] = k;
    mp_obj_t r[4];
    int n = 0;
    r[n++] = OBJ(take(np_reshape(orig, 1, (int[]){ orig->n }), at, 0));
    if(YES(a[1], false)) r[n++] = OBJ(at);
    if(YES(a[2], false)) r[n++] = OBJ(np_reshape(inv, orig->nd, orig->sh));
    if(YES(a[3], false)) r[n++] = OBJ(cnt);
    return n == 1 ? r[0] : mp_obj_new_tuple(n, r);
}
static mp_obj_t uniq(mp_obj_t o) { mp_obj_t q[4] = { o, MP_OBJ_NULL, MP_OBJ_NULL, MP_OBJ_NULL }; return npf_unique(q); }
static arr_t *isin(mp_obj_t e, mp_obj_t t)
{
    arr_t *x = np_array(e, -1), *s = np_array(uniq(t), -1), *r = np_like(x, T_BOOL);
    int dt = np_kind[np_promote(x->dt, s->dt)] == K_I ? T_I64 : T_F64;
    x = np_flat(x, dt);
    s = np_flat(s, dt);
    for(int i = 0; i < x->n; i++) { int k = place(np_kind[dt], s->p, s->n, x->p + i * 8, false); r->p[i] = k < s->n && !less(np_kind[dt], x->p + i * 8, s->p + k * 8); }
    np_tick(x->n * 8);
    return r;
}
NPF(isin, NPQ(isin), 2, NPQ(element), NPQ(test_elements), NPQ(invert)) { arr_t *r = isin(a[0], a[1]); return np_ret(YES(a[2], false) ? np_un(U_LNOT, r) : r); }
NPF(intersect1d, NPQ(intersect1d), 2, NPQ(ar1), NPQ(ar2)) { mp_obj_t u = uniq(a[0]); return np_subscr(u, OBJ(isin(u, a[1])), MP_OBJ_SENTINEL); }
NPF(setdiff1d, NPQ(setdiff1d), 2, NPQ(ar1), NPQ(ar2)) { mp_obj_t u = uniq(a[0]); return np_subscr(u, OBJ(np_un(U_LNOT, isin(u, a[1]))), MP_OBJ_SENTINEL); }
NPF(union1d, NPQ(union1d), 2, NPQ(ar1), NPQ(ar2)) { mp_obj_t v[3] = { a[0], a[1], MP_OBJ_NULL }; return uniq(npf_append(v)); }

//--- data ------------------------------------------------------------------------------------------------------------------

NPF(average, NPQ(average), 1, NPQ(a), NPQ(axis), NPQ(weights))
{
    NPX(sum); NPX(mean);
    mp_obj_t q[4] = { OBJ(A0), a[1], MP_OBJ_NULL, MP_OBJ_NULL };
    if(!GIVEN(a[2])) return npo_mean.fn(q);
    arr_t *x = A0, *w = np_array(a[2], -1);
    if(w->nd != x->nd || memcmp(w->sh, x->sh, x->nd * sizeof(int))) {
        if(!GIVEN(a[1])) TYPE("Axis must be specified when shapes of a and weights differ.");
        int ax = np_axis(a[1], x->nd);
        if(w->nd != 1 || w->n != x->sh[ax]) VALUE("Shape of weights must be consistent with shape of a along specified axis.");
        while(w->nd < x->nd - ax) w = with_axis(w, w->nd);
        w = np_stretch(w, x->nd, x->sh);
    }
    q[0] = OBJ(np_bin(B_MUL, x, w));
    mp_obj_t s = npo_sum.fn(q);
    q[0] = OBJ(np_copy_as(w, -1));
    mp_obj_t t = npo_sum.fn(q);
    if(!IS_ARR(t) && np_f64(t) == 0) np_no(&mp_type_ZeroDivisionError, "Weights sum to zero, can't be normalized");
    return np_binary(B_DIV, s, t);
}
NPF(histogram, NPQ(histogram), 1, NPQ(a), NPQ(bins), NPQ(range), NPQ(density))
{
    arr_t *x = np_array(OBJ(line_of(a[0])), T_F64), *e;
    double lo = 0, hi = 1;
    if(!GIVEN(a[1]) || np_scalar_dt(a[1]) >= 0) {
        int n = INT(a[1], 10);
        if(n < 1) VALUE("bins must be positive, when an integer");
        if(GIVEN(a[2])) { arr_t *r = np_flat(np_array(a[2], -1), T_F64); if(r->n != 2) VALUE("range: two numbers"); lo = D(r)[0]; hi = D(r)[1]; }
        else if(x->n) { lo = hi = D(x)[0]; for(int i = 1; i < x->n; i++) { if(D(x)[i] < lo) lo = D(x)[i]; if(D(x)[i] > hi) hi = D(x)[i]; } }
        if(!isfinite(lo) || !isfinite(hi)) VALUE("autodetected range of [%g, %g] is not finite", lo, hi);
        if(hi < lo) VALUE("max must be larger than min in range parameter.");
        if(lo == hi) { lo -= 0.5; hi += 0.5; }
        e = spaced(lo, hi, n + 1, true);
    }
    else {
        e = np_array(a[1], -1);
        arr_t *f = np_flat(e, T_F64);
        for(int i = 1; i < f->n; i++) if(D(f)[i] < D(f)[i - 1]) VALUE("bins must increase monotonically, when an array");
        if(f->n < 2) VALUE("bins: two edges at least");
    }
    arr_t *f = np_flat(e, T_F64), *h = np_new1(T_I64, f->n - 1);
    memset(h->p, 0, h->n * 8);
    int all = 0;
    for(int i = 0; i < x->n; i++) {
        double v = D(x)[i];
        if(!(v >= D(f)[0] && v <= D(f)[f->n - 1])) continue;
        int k = place(K_F, f->p, f->n, (char *)&v, true) - 1;
        I(h)[k == h->n ? k - 1 : k]++;
        all++;
    }
    np_tick(x->n * 8);
    if(!YES(a[3], false)) return np_tuple(2, OBJ(h), OBJ(e));
    arr_t *d = np_new1(T_F64, h->n);
    for(int i = 0; i < h->n; i++) D(d)[i] = I(h)[i] / (D(f)[i + 1] - D(f)[i]) / all;
    return np_tuple(2, OBJ(d), OBJ(e));
}
NPF(bincount, NPQ(bincount), 1, NPQ(x), NPQ(weights), NPQ(minlength))
{
    arr_t *x = A0, *w = GIVEN(a[1]) ? np_flat(np_array(a[1], -1), T_F64) : NULL;
    if(np_kind[x->dt] != K_I && x->n) TYPE("Cannot cast array data from dtype('float64') to dtype('int64') according to the rule 'safe'");
    x = np_flat(x, T_I64);
    i64 top = -1;
    for(int i = 0; i < x->n; i++) { if(I(x)[i] < 0) VALUE("'list' argument must have no negative elements"); if(I(x)[i] > top) top = I(x)[i]; }
    if(top > 0x3ffffff) m_malloc_fail(0x7fffffff);
    int n = (int)top + 1, min = INT(a[2], 0);
    if(w && w->n != x->n) VALUE("The weights and list don't have the same length.");
    arr_t *r = np_new1(w ? T_F64 : T_I64, n < min ? min : n);
    memset(r->p, 0, r->n * 8);
    for(int i = 0; i < x->n; i++) if(w) D(r)[I(x)[i]] += D(w)[i]; else I(r)[I(x)[i]]++;
    return OBJ(r);
}
NPF(interp, NPQ(interp), 3, NPQ(x), NPQ(xp), NPQ(fp), NPQ(left), NPQ(right))
{
    arr_t *x = np_array(a[0], -1), *u = np_flat(np_array(a[1], -1), T_F64), *v = np_flat(np_array(a[2], -1), T_F64), *f = np_flat(x, T_F64), *r = np_like(x, T_F64);
    int n = u->n;
    if(!n) VALUE("array of sample points is empty");
    if(v->n != n) VALUE("fp and xp are not of the same length.");
    for(int i = 0; i < f->n; i++) {
        double t = D(f)[i];
        int k = place(K_F, u->p, n, (char *)&t, true) - 1;
        D(r)[i] = isnan(t) ? t : k < 0 ? (GIVEN(a[3]) ? np_f64(a[3]) : D(v)[0]) : t > D(u)[n - 1] ? (GIVEN(a[4]) ? np_f64(a[4]) : D(v)[n - 1])
            : k >= n - 1 || t == D(u)[k] ? D(v)[k] : (D(v)[k + 1] - D(v)[k]) / (D(u)[k + 1] - D(u)[k]) * (t - D(u)[k]) + D(v)[k];
    }
    np_tick(f->n * 16);
    return np_ret(r);
}
typedef struct { double dx; double const *x; } step_t;
static void trap_line(void *in, int n, void *out, void *ctx)
{
    step_t *s = ctx;
    double const *y = in;
    double *t = m_new(double, n + 1);
    for(int i = 0; i + 1 < n; i++) t[i] = (s->x ? s->x[i + 1] - s->x[i] : s->dx) * (y[i + 1] + y[i]) / 2.0;
    *(double *)out = np_sum(t, n > 0 ? n - 1 : 0);
    m_del(double, t, n + 1);
}
static mp_obj_t trap(mp_obj_t *a)
{
    arr_t *y = A0, *x = GIVEN(a[1]) ? np_flat(np_array(a[1], -1), T_F64) : NULL;
    step_t s = { GIVEN(a[2]) ? np_f64(a[2]) : 1, x ? D(x) : NULL };
    mp_obj_t ax = GIVEN(a[3]) ? a[3] : MP_OBJ_NEW_SMALL_INT(-1);
    if(!y->nd) VALUE("trapezoid: a list of heights is needed");
    if(x && x->n != y->sh[np_axis(ax, y->nd)]) VALUE("operands could not be broadcast together with shapes (%d,) (%d,) ", x->n - 1, y->sh[np_axis(ax, y->nd)] - 1);
    return np_ret(np_lines(y, ax, false, K_F, T_F64, -1, trap_line, &s));
}
NPF(trapezoid, NPQ(trapezoid), 1, NPQ(y), NPQ(x), NPQ(dx), NPQ(axis)) { return trap(a); }
NPF(trapz, NPQ(trapz), 1, NPQ(y), NPQ(x), NPQ(dx), NPQ(axis)) { return trap(a); }
static void grad_line(void *in, int n, void *out, void *ctx)
{
    step_t *s = ctx;
    double const *y = in, *x = s->x;
    double *o = out;
    #define H(i) (x ? x[(i) + 1] - x[i] : s->dx)
    bool even = true;
    for(int i = 1; x && i + 1 < n; i++) even &= H(i) == H(0);
    for(int i = 1; i + 1 < n; i++) {
        double g = H(i - 1), h = H(i);
        o[i] = even ? (y[i + 1] - y[i - 1]) / (2.0 * g) : -h / (g * (g + h)) * y[i - 1] + (h - g) / (g * h) * y[i] + g / (h * (g + h)) * y[i + 1];
    }
    o[0] = (y[1] - y[0]) / H(0);
    o[n - 1] = (y[n - 1] - y[n - 2]) / H(n - 2);
}
NPF(gradient, NPQ(gradient), 1, NPQ(f), NPQ(varargs), NPQ(axis))
{
    arr_t *y = A0, *x = GIVEN(a[1]) && np_scalar_dt(a[1]) < 0 ? np_flat(np_array(a[1], -1), T_F64) : NULL;
    step_t s = { GIVEN(a[1]) && !x ? np_f64(a[1]) : 1, x ? D(x) : NULL };
    mp_obj_t o[ND];
    int from = 0, to = y->nd;
    if(GIVEN(a[2])) { from = np_axis(a[2], y->nd); to = from + 1; }
    for(int d = from; d < to; d++) {
        if(y->sh[d] < 2) VALUE("Shape of array too small to calculate a numerical gradient, at least (edge_order + 1) elements are required.");
        if(x && x->n != y->sh[d]) VALUE("when 1d, distances must match the length of the corresponding dimension");
        o[d - from] = OBJ(np_lines(y, MP_OBJ_NEW_SMALL_INT(d), false, K_F, T_F64, y->sh[d], grad_line, &s));
    }
    return to - from == 1 ? o[0] : mp_obj_new_tuple(to - from, o);
}
static arr_t *cov(mp_obj_t *a, int ddof, bool cor)
{
    arr_t *x = np_array(OBJ(A0), T_F64);
    if(GIVEN(a[1])) { mp_obj_t v[2] = { OBJ(atleast(x, 2)), OBJ(atleast(np_array(a[1], T_F64), 2)) }; x = join(v, 2, 0); }
    x = np_copy_as(atleast(x, 2), -1);
    int r = x->sh[0], n = x->sh[1];
    for(int i = 0; i < r; i++) { double *v = D(x) + i * n, m = np_sum(v, n) / n; for(int j = 0; j < n; j++) v[j] -= m; }
    arr_t *c = ARR(np_matmul(OBJ(x), OBJ(np_swap(x, 0, 1))));
    for(int i = 0; i < c->n; i++) D(c)[i] /= n - ddof;
    if(cor) {
        double *s = m_new(double, r + 1);
        for(int i = 0; i < r; i++) s[i] = sqrt(D(c)[i * r + i]);
        for(int i = 0; i < r; i++) for(int j = 0; j < r; j++) { double t = D(c)[i * r + j] / s[i] / s[j]; D(c)[i * r + j] = t > 1 ? 1 : t < -1 ? -1 : t; }
    }
    return c;
}
NPF(cov, NPQ(cov), 1, NPQ(m), NPQ(y), NPQ(rowvar), NPQ(bias), NPQ(ddof))
{
    if(!YES(a[2], true)) a[0] = OBJ(transposed(atleast(A0, 2), MP_OBJ_NULL));
    arr_t *c = cov(a, INT(a[4], YES(a[3], false) ? 0 : 1), false);
    return c->n == 1 ? np_get(T_F64, c->p) : OBJ(c);
}
NPF(corrcoef, NPQ(corrcoef), 1, NPQ(x), NPQ(y), NPQ(rowvar))
{
    if(!YES(a[2], true)) a[0] = OBJ(transposed(atleast(A0, 2), MP_OBJ_NULL));
    arr_t *c = cov(a, 0, true);
    return c->n == 1 ? np_get(T_F64, c->p) : OBJ(c);
}

//--- a function on every element ------------------------------------------------------------------------------------------------

typedef struct { mp_obj_base_t base; mp_obj_t f; } vec_t;
static mp_obj_t vec_make(mp_obj_type_t const *type, size_t n, size_t kw, mp_obj_t const *v)
{
    mp_arg_check_num(n, kw, 1, 1, false);
    vec_t *o = mp_obj_malloc(vec_t, type);
    o->f = v[0];
    return MP_OBJ_FROM_PTR(o);
}
static mp_obj_t vec_call(mp_obj_t self, size_t n, size_t kw, mp_obj_t const *v)
{
    arr_t *x[ND], t;
    mp_arg_check_num(n, kw, 1, ND, false);
    t.nd = 0;
    for(size_t i = 0; i < n; i++) { x[i] = np_array(v[i], -1); int sh[ND], nd = np_shapes(&t, x[i], sh); t.nd = (uint8_t)nd; memcpy(t.sh, sh, sizeof sh); }
    int all = 1;
    for(int i = 0; i < t.nd; i++) all *= t.sh[i];
    if(!all) VALUE("cannot call vectorize on size 0 inputs unless otypes is set");
    for(size_t i = 0; i < n; i++) x[i] = np_flat(np_stretch(x[i], t.nd, t.sh), -1);
    mp_obj_t l = mp_obj_new_list(all, NULL), *o = ((mp_obj_list_t *)MP_OBJ_TO_PTR(l))->items;
    for(int i = 0; i < all; i++) o[i] = mp_const_none;
    for(int i = 0; i < all; i++) {
        mp_obj_t q[ND];
        for(size_t j = 0; j < n; j++) q[j] = np_get(x[j]->dt, x[j]->p + (long)i * np_size[x[j]->dt]);
        o[i] = mp_call_function_n_kw(((vec_t *)MP_OBJ_TO_PTR(self))->f, n, 0, q);
    }
    /* (as numpy: the type of the first answer) */
    int dt = np_scalar_dt(o[0]);
    return np_ret(np_reshape(np_array(l, dt), t.nd, t.sh));
}
MP_DEFINE_CONST_OBJ_TYPE(np_vectorize_type, MP_QSTR_vectorize, MP_TYPE_FLAG_NONE, make_new, vec_make, call, vec_call);
NPF(apply_along_axis, NPQ(apply_along_axis), 3, NPQ(func1d), NPQ(axis), NPQ(arr))
{
    arr_t *x = np_array(a[2], -1);
    int ax = np_axis(a[1], x->nd);
    if(x->nd == 1) return OBJ(np_array(mp_call_function_1(a[0], OBJ(x)), -1));
    if(x->nd != 2) VALUE("apply_along_axis: two dimensions at most");
    mp_obj_t l = mp_obj_new_list(0, NULL);
    for(int i = 0; i < x->sh[1 - ax]; i++) mp_obj_list_append(l, mp_call_function_1(a[0], OBJ(np_at(x, 1 - ax, i))));
    arr_t *r = np_array(l, -1);
    return OBJ(r->nd == 2 && ax == 0 ? np_swap(r, 0, 1) : r);
}

//--- the array's own ---------------------------------------------------------------------------------------------------------------

NPF(astype, NPQ(astype), 2, NPQ(a), NPQ(dtype)) { return OBJ(np_copy_as(ARR(a[0]), np_dt_of(a[1]))); }
NPF(tolist, NPQ(tolist), 1, NPQ(a)) { return np_list(ARR(a[0])); }
NPF(fill, NPQ(fill), 2, NPQ(a), NPQ(value)) { arr_t *x = ARR(a[0]); np_put(x, np_array(a[1], np_scalar_dt(a[1]) < 0 ? -1 : x->dt)); return mp_const_none; }
NPF(item, NPQ(item), 1, NPQ(a), NPQ(i))
{
    arr_t *x = ARR(a[0]);
    if(!GIVEN(a[1])) { if(x->n != 1) VALUE("can only convert an array of size 1 to a Python scalar"); return np_get(x->dt, x->p); }
    return np_subscr(OBJ(np_reshape(x, 1, (int[]){ x->n })), a[1], MP_OBJ_SENTINEL);
}
NPF(shape, NPQ(shape), 1, NPQ(a)) { return mp_load_attr(OBJ(A0), MP_QSTR_shape); }
NPF(ndim, NPQ(ndim), 1, NPQ(a)) { return MP_OBJ_NEW_SMALL_INT(A0->nd); }
NPF(size, NPQ(size), 1, NPQ(a), NPQ(axis)) { arr_t *x = A0; return MP_OBJ_NEW_SMALL_INT(GIVEN(a[1]) ? x->sh[np_axis(a[1], x->nd)] : x->n); }
NPF(isscalar, NPQ(isscalar), 1, NPQ(element)) { return mp_obj_new_bool(np_scalar_dt(a[0]) >= 0 || mp_obj_is_str(a[0])); }
NPF(iscomplexobj, NPQ(iscomplexobj), 1, NPQ(x)) { return mp_obj_new_bool(A0->dt == T_C128); }
NPF(angle, NPQ(angle), 1, NPQ(z), NPQ(deg)) { mp_obj_t r = np_unary(U_ANGLE, a[0]); return YES(a[1], false) ? np_unary(U_DEG, r) : r; }
NPF(nan_to_num, NPQ(nan_to_num), 1, NPQ(x), NPQ(nan))
{
    arr_t *x = np_copy_as(A0, -1);
    if(x->dt != T_F64 && x->dt != T_F32) return np_ret(x);
    double nan_ = GIVEN(a[1]) ? np_f64(a[1]) : 0, big = x->dt == T_F64 ? 1.7976931348623157e308 : 3.4028234663852886e38;
    for(int i = 0; i < x->n; i++) {
        double v;
        char *p = x->p + i * np_size[x->dt];
        np_load(x->dt, p, 0, 1, K_F, &v);
        if(!isfinite(v)) { v = isnan(v) ? nan_ : v > 0 ? big : -big; np_store(x->dt, p, 0, 1, K_F, &v); }
    }
    return np_ret(x);
}

NPF(compress, NPQ(compress), 2, NPQ(condition), NPQ(a), NPQ(axis))
{
    /* (as a method the array comes first) */
    int m = IS_ARR(a[0]) && ARR(a[0])->dt != T_BOOL;
    arr_t *c = np_flat(np_array(a[m], T_BOOL), -1), *x = np_array(a[!m], -1);
    if(!GIVEN(a[2])) x = np_reshape(x, 1, (int[]){ x->n });
    mp_obj_t q[3] = { OBJ(x), OBJ(np_nonzero1(c)), GIVEN(a[2]) ? a[2] : MP_OBJ_NEW_SMALL_INT(0) };
    return npo_take.fn(q);
}
/* (the calculator has the high byte first, a PC the low one: here as on a PC) */
NPF(tobytes, NPQ(tobytes), 1, NPQ(a))
{
    arr_t *x = np_flat(np_array(a[0], -1), -1);
    int size = np_size[x->dt], one = x->dt == T_C128 ? 8 : size;
    vstr_t v;
    vstr_init_len(&v, (size_t)x->n * size);
    for(int i = 0; i < x->n * size; i++) v.buf[i] = x->p[MP_ENDIANNESS_LITTLE ? i : i / one * one + one - 1 - i % one];
    return mp_obj_new_bytes_from_vstr(&v);
}
