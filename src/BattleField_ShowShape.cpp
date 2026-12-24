#include "game/battle_effect_funcs.h"
#include "game/battle_field_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void BattleField_ShowShape(int param_1, unsigned int name, unsigned char param_3)
{
    unsigned int new_var2;
    int *new_var;
    int *piVar1;
    new_var2 = BattleEffect_GetField(0);
    new_var = (int *)new_var2;
    piVar1 = new_var;
    if (piVar1 != (int *)0x0) {
        Model_ShowMesh((Model *)(((*piVar1) + (param_1 * 0x6c0)) + 0x10), (const char *)name, (0, param_3));
    }
    return;
}
}
