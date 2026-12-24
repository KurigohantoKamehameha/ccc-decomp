#include "game/actor_motion.h"

int Model_FindBoneIndex(int, int); void Model_GetBoneWorldMatrix(int, int, float *); float Mat4_GetYaw(float *);
void LookAt_ReadBodyYaw(struct ActorMotion *o){ float m[16]; int k = Model_FindBoneIndex(o->model, 2); Model_GetBoneWorldMatrix(o->model, k, m); o->z.origin = Mat4_GetYaw(m) * 57.29578f; o->z.current = 0.0f; }
