#include "game/collision.h"
#include "game/collision_group.h"
#include "game/vec.h"

extern "C" int CollisionData_RayCast(void *, Vec3WA *, Vec3WA *, int, void *, Vec4A *, Vec3WA *, int, Mat4 *);

extern "C" int CollisionGroup_RayCast(CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n;
    Vec4A hit;
    Vec4A best;
    int ret = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *s = (Collision *)it->data;
        if (s->flags & 2) {
            if (s->flags & 1) {
                int r = CollisionData_RayCast(s->data, a, b, m, s->useGrid, &hit, &n, id, &s->matrix);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            } else {
                int r = CollisionData_RayCast(s->data, a, b, m, s->useGrid, &hit, &n, id, 0);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            }
        }
    }
    if (ret && out)
        *out = best;
    return ret;
}
