#include "game/bg_field_funcs.h"

extern "C" {
void BgField_SetModelFlag145(int param_1, int param_2, unsigned char param_3)
{
    unsigned int *puVar1;

    puVar1 = (unsigned int *)(*(int *)(param_1 + 8) + param_2 * 0x6c0);
    if ((puVar1 != (unsigned int *)0x0) && ((*puVar1 & 1) != 0)) {
        *(unsigned char *)((int)puVar1 + 0x155) = param_3 != '\0';
    }
    return;
}
}
