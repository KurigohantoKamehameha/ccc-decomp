#include "game/collision.h"
#include "game/collision_group.h"
#include "game/vec.h"
#include "game/collision_data_funcs.h"
#include "game/collision_group_funcs.h"

int CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, int m, int, Vec4A *out, Vec3WA *on, Vec3WA *id, float rad)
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
                int r = (int)CollisionData_SphereCast((CollisionMesh *)s->data, a, m, (int)s->useGrid, &hit, &n, (int *)id, &s->matrix, rad);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            } else {
                int r = (int)CollisionData_SphereCast((CollisionMesh *)s->data, a, m, (int)s->useGrid, &hit, &n, (int *)id, 0, rad);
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
