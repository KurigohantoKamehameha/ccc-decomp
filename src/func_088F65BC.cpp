struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct Shape { void *f0; int flags; int f8; void *fC; int f10; };
struct Node { Shape *data; Node *next; };
struct Grp { char p[0x50]; Node head; };
extern "C" int func_088F74D0(void *, V *, int, void *, V4 *, V *, int, int *, float);
extern "C" int func_088F65BC(Grp *g, V *a, int m, int, V4 *out, V *on, int id, float rad)
{
    V n;
    V4 hit;
    V4 best;
    int ret = 0;
    best.w = -999999.9f;
    for (Node *it = g->head.next; it != &g->head; it = it->next) {
        Shape *s = it->data;
        if (s->flags & 2) {
            if (s->flags & 1) {
                int r = func_088F74D0(s->f0, a, m, s->fC, &hit, &n, id, &s->f10, rad);
                if (r && best.w <= hit.w) { ret = r; if (on) *on = n; best = hit; }
            } else {
                int r = func_088F74D0(s->f0, a, m, s->fC, &hit, &n, id, 0, rad);
                if (r && best.w <= hit.w) { ret = r; if (on) *on = n; best = hit; }
            }
        }
    }
    if (ret && out) *out = best;
    return ret;
}
