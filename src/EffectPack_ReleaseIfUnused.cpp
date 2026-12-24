#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"

void EffectPack_ReleaseIfUnused(EffectPack *effectPack)
{
    if ((effectPack->flags & 0x1) == 0) {
        return;
    }
    if (effectPack->refCount > 0) {
        return;
    }
    EffectPack_Release(effectPack);
    return;
}
