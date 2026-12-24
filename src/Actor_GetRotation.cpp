#include "game/vec.h"
#include "game/actor_funcs.h"

extern "C" {
extern float sceVfpuScalarAtan2(float, float);

AnyVec3 *Actor_GetRotation(Actor *actor)
{
    if (actor->rot.x == 0.0f && actor->rot.z == 0.0f)
        actor->rot.y = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    return ((Vec3 *)&actor->rot);
}
}
