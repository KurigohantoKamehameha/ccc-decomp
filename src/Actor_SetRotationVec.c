#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/actor.h"
void Actor_SetRotationVec(Actor *actor, Vec3 *v)
{
    Vec3 *r;
    actor->rot.x = v->x;
    actor->rot.y = v->y;
    actor->rot.z = v->z;
    r = ((Vec3 *)&actor->rot);
    actor->resource.rotation.x = r->x;
    actor->resource.rotation.y = r->y;
    actor->resource.rotation.z = r->z;
    Actor_SetRotY(actor, v->y);
}
