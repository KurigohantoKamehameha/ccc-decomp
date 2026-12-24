#include "game/actor_motion.h"

extern "C" {
int Model_FindBoneIndex(int, int);
void Model_GetBoneWorldMatrix(int, int, float *);
float Mat4_GetYaw(float *);

void LookAt_ReadBodyYaw(struct ActorMotion *motion)
{
    float m[16];
    int k = Model_FindBoneIndex(motion->model, 2);
    Model_GetBoneWorldMatrix(motion->model, k, m);
    motion->z.origin = Mat4_GetYaw(m) * 57.29578f;
    motion->z.current = 0.0f;
}
}
