#include "game/vec.h"
#include "game/actor.h"
extern float sceVfpuScalarAtan2(float, float);

Vec3 *Actor_GetRotation(Actor *actor)
{
    if (actor->rot.x == 0.0f && actor->rot.z == 0.0f) actor->rot.y = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    return ((Vec3 *)&actor->rot);
}
