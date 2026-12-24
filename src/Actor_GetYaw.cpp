#include "game/vec.h"
#include "game/actor_funcs.h"

extern "C" {
extern float sceVfpuScalarAtan2(float, float);

float Actor_GetYaw(Actor *actor)
{
    if (actor->rot.x == 0.0f && actor->rot.z == 0.0f)
        actor->rot.y = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    return actor->rot.y;
}
}
