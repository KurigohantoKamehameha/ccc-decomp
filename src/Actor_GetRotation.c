#include "game/vec.h"
#include "game/actor.h"
extern float sceVfpuScalarAtan2(float, float);

Vec3 *Actor_GetRotation(Actor *a)
{
    if (a->rot.x == 0.0f && a->rot.z == 0.0f) a->rot.y = sceVfpuScalarAtan2(a->forward.x, a->forward.z);
    return ((Vec3 *)&a->rot);
}
