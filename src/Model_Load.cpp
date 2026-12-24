#include "game/funcs.h"

extern "C" {
typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef unsigned int uint;
int Model_CreateTextures(...);
int Model_CreateInstanceData(...);
int Model_Relocate(...);
int sceKernelDcacheWritebackRange(...);

void Model_Load(uint *param_1, undefined4 param_2, uint param_3, undefined1 param_4)
{
    uint uVar1;
    undefined4 uVar2;
    undefined4 local_20;
    uint new_var;
    uVar2 = 0;
    if (((param_3 ^ 0) & 0x4000) != 0) {
        uVar2 = 4;
    }
    uVar1 = (uint)File_Load((void *)param_2, uVar2, (int)&local_20, 0xffffffff, 0, 0);
    param_1[1] = uVar1;
    new_var = *param_1;
    *param_1 = new_var | param_3;
    *((undefined1 *)(param_1 - -0x8a)) = param_4;
    Model_Relocate(param_1);
    if (((*param_1) & 2) != 0) {
        Model_CreateTextures(param_1);
    }
    Model_CreateInstanceData(param_1, param_4);
    sceKernelDcacheWritebackRange(param_1[1], local_20);
    return;
}
}
