#include "game/look_at_funcs.h"
#include "game/mat4_funcs.h"

float LookAt_GetMatrixYawDeg(Bone *t, int a)
{
    return Mat4_GetYaw((void *)a) * 57.29578f;
}
