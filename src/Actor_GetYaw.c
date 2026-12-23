#include "game/vec.h"
#include "game/actor.h"
extern float sceVfpuScalarAtan2(float, float);
float Actor_GetYaw(Actor *a)
{
    if (a->rot.x == 0.0f && a->rot.z == 0.0f) a->rot.y = sceVfpuScalarAtan2(a->forward.x, a->forward.z);
    return a->rot.y;
}
