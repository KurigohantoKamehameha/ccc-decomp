struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
extern "C" { void Vfpu_Vec3Sub(V3 *, const V *, const V *); float func_08999498(float); float func_089991EC(float); }
inline void Copy(V &o, const V3 &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Len(const V &v) { return func_08999498(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Obj { char p[0xEC]; int flags; char q[0x80]; V pos; };
struct Node { Obj *data; Node *next; };
struct List { char p[0x230]; Node head; };
extern "C" { extern List *g_FieldObjLists[4]; void *func_089617B4(void); int func_08918F5C(void *, const V *, const V *); }
extern "C" Obj *func_088DBA64(V *pos, int mask, int excl, float *dist)
{
    V d;
    V n;
    V *pn = &n;
    float best = 99999.0f;
    Obj *ret = 0;
    for (int i = 0; i < 4; i++) {
        Node *h = &g_FieldObjLists[i]->head;
        for (Node *it = h->next; it != &g_FieldObjLists[i]->head; it = it->next) {
            Obj *o = it->data;
            if ((o->flags & mask) && !(o->flags & excl)) {
                float len;
                int t = func_08918F5C(func_089617B4(), pos, &o->pos);
                if (t == -1 || t < 4) {
                    Sub(n, *pos, o->pos);
                    d = n;
                    len = Len(d);
                } else {
                    len = (float)(t * 4);
                }
                if (len < best) {
                    best = len;
                    ret = o;
                }
            }
        }
    }
    if (dist) *dist = best;
    return ret;
}
