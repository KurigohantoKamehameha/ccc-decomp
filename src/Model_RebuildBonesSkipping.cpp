#include "game/model_funcs.h"

extern "C" {
void Model_RebuildBonesSkipping(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    int iVar1;
    if ((((*((int *)(param_1 + 4))) != 0) && ((iVar1 = (int)Model_GetBoneById((Model *)param_1, param_2), iVar1 != 0))) &&
        ((iVar1 = Model_FindBoneByName((Model *)param_1, (const char *)iVar1), ((-1) + 1) <= iVar1))) {
        Model_RebuildBoneTreeSkipping((void *)param_1, param_2, (int *)param_3, param_4, 0);
    }
    return;
}
}
