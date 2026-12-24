#include "game/bone_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
unsigned int Bone_GetPosition(unsigned int *param_1, unsigned int param_2, unsigned int param_3, int arg3)
{
    unsigned char auStack_50[48];
    unsigned char auStack_20[16];

    Model_GetWorldMatrixById((Model *)*param_1, param_3, auStack_50);
    sceVfpuMemcpy((unsigned int *)param_2, (unsigned int *)auStack_20, 0xc);
    return param_2;
}
}
