#include "game/battle_effect_funcs.h"
#include "game/hougu_field_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void HouguField_ShowShape(int param_1, unsigned int name, unsigned char show)
{
    int *piVar1;

    piVar1 = (int *)BattleEffect_GetField(1);
    if (piVar1 != (int *)0x0) {
        Model_ShowMesh((Model *)(*piVar1 + param_1 * 0x6c0 + 0x10), (const char *)name, show);
    }
    return;
}
}
