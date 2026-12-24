#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"

extern "C" int EffectTexture_ClearCurrent();

void EffectPack_Clear(EffectPack *effectPack)
{
    effectPack->id = 0;
    effectPack->name = 0;
    effectPack->effects = 0;
    effectPack->textures = 0;
    effectPack->models = 0;
    effectPack->f14 = 0;
    effectPack->refCount = 0;
    effectPack->effectCount = 0;
    effectPack->textureCount = 0;
    effectPack->modelCount = 0;
    EffectTexture_ClearCurrent();
}
