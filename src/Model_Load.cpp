#include "game/funcs.h"

extern "C" {

int Model_CreateTextures(...);
int Model_CreateInstanceData(...);
int Model_Relocate(...);
int sceKernelDcacheWritebackRange(...);

void Model_Load(unsigned int *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4)
{
    unsigned int uVar1;
    unsigned int uVar2;
    unsigned int local_20;
    unsigned int new_var;
    uVar2 = 0;
    if (((param_3 ^ 0) & 0x4000) != 0) {
        uVar2 = 4;
    }
    uVar1 = (unsigned int)File_Load((void *)param_2, uVar2, (int)&local_20, 0xffffffff, 0, 0);
    param_1[1] = uVar1;
    new_var = *param_1;
    *param_1 = new_var | param_3;
    *((unsigned char *)(param_1 - -0x8a)) = param_4;
    Model_Relocate(param_1);
    if (((*param_1) & 2) != 0) {
        Model_CreateTextures(param_1);
    }
    Model_CreateInstanceData(param_1, param_4);
    sceKernelDcacheWritebackRange(param_1[1], local_20);
    return;
}
}
