#include "game/bg_field_funcs.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/bg_field_globals.h"

extern "C" {

void BgField_ChangeModelTexAnim(BgField *bgField, int param_2, unsigned int param_3)
{
    unsigned int *puVar1;
    unsigned int *puVar2;
    unsigned char auStack_110[256];

    puVar2 = (unsigned int *)(((unsigned int *)bgField)[2] + param_2 * 0x6c0);
    if ((puVar2 != (unsigned int *)0x0) && ((*puVar2 & 1) != 0)) {
        memset(auStack_110, 0, 0xff);
        sprintf((char *)auStack_110, D_08A1FFE4, *((unsigned int *)bgField), param_3);
        puVar1 = puVar2 + 0x90;
        UvAnimData_Release((UvAnimData *)puVar1);
        UvAnimData_LoadFileMode4((UvAnimData *)puVar1, (char *)auStack_110);
        Model_SetUvAnim((Model *)(puVar2 + 4), (int *)puVar1);
    }
    return;
}
}
