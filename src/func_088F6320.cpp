struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct Shape { void *f0; int flags; int f8; void *fC; int f10; };
extern "C" void *func_088F6ABC(void *, V *, V *, int, void *, V4 *, V *, int, int *);
extern "C" void *func_088F6320(Shape *s, V *a, V *b, int m, V4 *out, V *on, int id)
{
    V n; V4 hit;
    V4 best;
    void *ret = 0; void *r = 0;
    best.w = -999999.9f;
    Shape *shape = s;
    if (!(shape->flags & 2)) return 0;
    if (shape->flags & 1) {
        r = func_088F6ABC(shape->f0, a, b, m, shape->fC, &hit, &n, id, &shape->f10);
        if (r) {
            if (!(best.w <= hit.w)) return 0;
            ret = r;
            if (on) *on = n;
            best = hit;
        }
    } else {
        r = func_088F6ABC(shape->f0, a, b, m, shape->fC, &hit, &n, id, 0);
        if (r) {
            if (!(best.w <= hit.w)) return 0;
            ret = r;
            if (on) *on = n;
            best = hit;
        }
    }
    if (ret && out) *out = best;
    return ret;
}
