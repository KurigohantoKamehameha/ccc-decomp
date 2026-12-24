#include "game/field_scene_funcs.h"

extern "C" {
unsigned int *FieldScene_GetPoint(int param_1, int param_2, unsigned int *param_3)
{
    unsigned int *puVar1;
    unsigned int new_var2;
    int *new_var;
    int *piVar2;
    piVar2 = *((int **)(param_1 + 0x54));
    new_var = (int *)0x0;
    if (((piVar2 == new_var) || ((*piVar2) <= param_2)) != 0) {
        return (unsigned int *)0x0;
    }
    puVar1 = (unsigned int *)((*((int *)(param_1 + 0xc4))) + (new_var2 = piVar2[param_2 + 1]));
    *param_3 = *puVar1;
    return puVar1 + 1;
}
}
