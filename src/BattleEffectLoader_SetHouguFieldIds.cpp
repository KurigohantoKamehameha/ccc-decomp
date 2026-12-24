#include "game/battle_effect_loader_funcs.h"

extern "C" {
void BattleEffectLoader_SetHouguFieldIds(int param_1, unsigned int *param_2, unsigned int param_3, int arg3)
{
    int iVar1;

    if (param_2 != (unsigned int *)0x0) {
        if (2 < param_3) {
            param_3 = 2;
        }
        iVar1 = 0;
        if (iVar1 < (int)param_3) {
            do {
                iVar1 = iVar1 + 1;
                *(unsigned int *)(param_1 + 0x3a4) = *param_2;
                param_2 = param_2 + 1;
                param_1 = param_1 + 4;
            } while (iVar1 < (int)param_3);
        }
    }
    return;
}
}
