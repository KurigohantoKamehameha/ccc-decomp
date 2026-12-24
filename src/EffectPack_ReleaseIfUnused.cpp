#include "game/effect_pack.h"

extern "C" int EffectPack_Release(EffectPack *, int);

extern "C" void EffectPack_ReleaseIfUnused(EffectPack *effectPack)
{
    if ((effectPack->flags & 0x1) == 0) {
        return;
    }
    if (effectPack->refCount > 0) {
        return;
    }
    EffectPack_Release(effectPack, effectPack->refCount);
    return;
}
