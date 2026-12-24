#include "game/actor.h"

extern "C" Vec3 *Actor_GetPos(Actor *actor, Vec3 *out)
{
    out->x = actor->pos.x;
    out->y = actor->pos.y;
    out->z = actor->pos.z;
    return out;
}
