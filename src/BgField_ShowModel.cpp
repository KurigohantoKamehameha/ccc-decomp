#include "game/bg_field_funcs.h"

extern "C" {
void BgField_ShowModel(BgField *bgField, int param_2)
{
    int param_1 = (int)bgField;
    unsigned int *puVar1;
    unsigned int uVar2;
    puVar1 = (unsigned int *)((*((int *)(param_1 + 8))) + (param_2 * 0x6c0));
    if ((puVar1 != (unsigned int *)0x0) && (((*puVar1) & 0x20) != 0)) {
        uVar2 = (*puVar1) & 0xffffffdf;
        *puVar1 = uVar2;
        *puVar1 = uVar2;
        *puVar1 = (*puVar1) | 1;
    }
    return;
}
}
