#include "game/actor_funcs.h"

void Actor_SetPosVec(Actor *actor, const AnyVec3 *position)
{
    const Vec3 *p = (const Vec3 *)position;
    Actor_SetPos(actor, p->x, p->y, p->z);
}
