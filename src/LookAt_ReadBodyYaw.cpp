#include "game/actor_motion.h"
#include "game/look_at_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void LookAt_ReadBodyYaw(ActorMotion *motion)
{
    float m[16];
    int k = Model_FindBoneIndex((Model *)motion->model, 2);
    Model_GetBoneWorldMatrix((Model *)motion->model, (void *)k, m);
    motion->z.origin = Mat4_GetYaw(m) * 57.29578f;
    motion->z.current = 0.0f;
}
}
