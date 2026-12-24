#include "game/bone_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
float *Bone_GetRotation(int *p, float *out, int a)
{
    float m[16];
    Model_GetWorldMatrixById((Model *)*p, a, m);
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}
}
