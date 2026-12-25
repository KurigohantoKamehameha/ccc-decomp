#include "game/effect_pack_funcs.h"

extern "C" {
int EffectModel_Clone();

unsigned int EffectPack_CloneModel(int param_1, int param_2)
{
    unsigned int uVar1;

    if ((*(int *)(param_1 + 0x10) == 0) || (*(int *)(*(int *)(param_1 + 0x10) + param_2 * 4) == 0)) {
        return 0;
    }
    uVar1 = EffectModel_Clone();
    return uVar1;
}
}
