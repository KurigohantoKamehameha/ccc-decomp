#include "game/effect_model_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"

extern "C" {
unsigned int EffectPack_CloneModel(int effectPackArg, int index)
{
    EffectPack *effectPack = (EffectPack *)effectPackArg;
    if (!effectPack->models || !effectPack->models[index])
        return 0;
    return (unsigned int)EffectModel_Clone(effectPack->models[index]);
}
}
