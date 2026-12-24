#include "game/effect_pack.h"

extern "C" int EffectTexture_ClearCurrent();

extern "C" int EffectPack_Clear(EffectPack *p0)
{
    p0->id = 0;
    p0->name = 0;
    p0->effects = 0;
    p0->textures = 0;
    p0->models = 0;
    p0->f14 = 0;
    p0->refCount = 0;
    p0->effectCount = 0;
    p0->textureCount = 0;
    p0->modelCount = 0;
    int r0 = EffectTexture_ClearCurrent();
    return r0;
}
