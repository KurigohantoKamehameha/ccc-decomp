#include "game/effect_pack_funcs.h"

extern "C" {
int EffectModel_Clone();

unsigned int EffectPack_CloneModel(int effectPack, int index)
{
    unsigned int result;

    if ((*(int *)(effectPack + 0x10) == 0) || (*(int *)(*(int *)(effectPack + 0x10) + index * 4) == 0)) {
        return 0;
    }
    result = EffectModel_Clone();
    return result;
}
}
