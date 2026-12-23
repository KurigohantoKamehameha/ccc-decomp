#include "game/vec.h"

struct Shape { void *f0; int flags; int f8; void *fC; int f10; };
struct Node { Shape *data; Node *next; };
struct Grp { char p[0x50]; Node head; };
extern "C" void *CollisionData_SphereCast(void *, Vec3WA *, int, void *, Vec4A *, Vec3WA *, int, int *, float);
extern "C" void *Collision_SphereCast(Shape *s, Vec3WA *a, int m, int zz, Vec4A *out, Vec3WA *on, int id, float rad)
{
    Vec3WA k1;
    Vec4A q;
    void *s2 = 0;
    void *res = 0;
    Vec4A i1;
    i1.w = -999999.9f;
    Shape * shape = s;
    if (!shape || !(shape->flags & 2)) return 0;
    if (shape->flags & 1) {
        res = CollisionData_SphereCast(shape->f0, a, m, shape->fC, &q, &k1, id, &shape->f10, rad);
        if (res) {
            if (!(i1.w <= q.w)) return 0;
            s2 = res;
            if (on) *on = k1;
            i1 = q;
        }
    }
    else {
        res = CollisionData_SphereCast(shape->f0, a, m, shape->fC, &q, &k1, id, 0, rad);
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
