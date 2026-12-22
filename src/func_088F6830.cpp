struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct Shape { void *f0; int flags; int f8; void *fC; int f10; };
struct Node { Shape *data; Node *next; };
struct Grp { char p[0x50]; Node head; };
extern "C" void *func_088F74D0(void *, V *, int, void *, V4 *, V *, int, int *, float);
extern "C" void *func_088F6830(Shape *s, V *a, int m, int zz, V4 *out, V *on, int id, float rad)
{
    V k1;
    V4 q;
    void *s2 = 0;
    void *res = 0;
    V4 i1;
    i1.w = -999999.9f;
    Shape * shape = s;
    if (!shape || !(shape->flags & 2)) return 0;
    if (shape->flags & 1) {
        res = func_088F74D0(shape->f0, a, m, shape->fC, &q, &k1, id, &shape->f10, rad);
        if (res) {
            if (!(i1.w <= q.w)) return 0;
            s2 = res;
            if (on) *on = k1;
            i1 = q;
        }
    }
    else {
        res = func_088F74D0(shape->f0, a, m, shape->fC, &q, &k1, id, 0, rad);
        if (res) {
            if (!(i1.w <= q.w)) return 0;
            s2 = res;
            if (on) *on = k1;
            i1 = q;
        }
    }
    if (s2 && out) *out = i1;
    return s2;
}
