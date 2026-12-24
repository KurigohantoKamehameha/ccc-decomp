#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void BgField_SetModelScroll(float param_1, int param_2, int param_3)
{
    unsigned int *puVar1;
    unsigned int *p0;
    puVar1 = (unsigned int *)((*((int *)(param_2 + 8))) + (param_3 * 0x6c0));
    if ((puVar1 != (unsigned int *)0x0) && ((p0, ((*puVar1) & 1) != 0))) {
        Model_SetUvAnimSpeed((Model *)(puVar1 + 4), param_1);
        Model_SetColorAnimSpeed((Model *)(puVar1 + 4), param_1);
        Model_SetMaterialAnimSpeed((Model *)(puVar1 + 4), param_1);
    }
    return;
}
}
