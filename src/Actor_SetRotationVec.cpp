#include "game/vec.h"
#include "game/actor_funcs.h"

extern "C" {
void Actor_SetRotationVec(Actor *actor, const AnyVec3 *rotation)
{
    const Vec3 *v = (const Vec3 *)rotation;
    Vec3 *r;
    actor->rot.x = v->x;
    actor->rot.y = v->y;
    actor->rot.z = v->z;
    r = ((Vec3 *)&actor->rot);
    actor->model.rotation.x = r->x;
    actor->model.rotation.y = r->y;
    actor->model.rotation.z = r->z;
    Actor_SetRotY(actor, v->y);
}
}
