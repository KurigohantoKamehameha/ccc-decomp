#include "game/field_model_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void FieldModel_PlayAnim(int *param_1, int param_2, int param_3)
{
    unsigned int *puVar1;

    puVar1 = (unsigned int *)(*param_1 + param_2 * 0x240);
    Model_AddMotion((Model *)puVar1, (Motion *)(param_1[0x19] + param_3 * 8));
    Model_PlayMotion((Model *)puVar1, 0, 0, 1, '\0', 0.0);
    return;
}
}
