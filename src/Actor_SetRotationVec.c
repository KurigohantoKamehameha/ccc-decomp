#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/actor.h"
void Actor_SetRotationVec(Actor *a, Vec3 *v)
{
    Vec3 *r;
    a->rot.x = v->x;
    a->rot.y = v->y;
    a->rot.z = v->z;
    r = ((Vec3 *)&a->rot);
    a->resource.rotation.x = r->x;
    a->resource.rotation.y = r->y;
    a->resource.rotation.z = r->z;
    Actor_SetRotY(a, v->y);
}
