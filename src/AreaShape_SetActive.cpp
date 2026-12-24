#include "game/area_shape_funcs.h"

extern "C" {
void AreaShape_SetActive(unsigned int param_1, int param_2)
{
    unsigned int *puVar1;
    unsigned int uVar2;
    puVar1 = (unsigned int *)AreaShape_FindById(param_1);
    if (puVar1 != (unsigned int *)0x0) {
        if (!(param_2 == 0)) {
            uVar2 = (*puVar1) & 0xfffffffe;
        } else {
            uVar2 = (*puVar1) | 1;
        }
        *puVar1 = uVar2;
    }
    return;
}
}
