#include "game/effect_pack.h"

extern "C" int EffectPack_Release(EffectPack *, int);

extern "C" void EffectPack_ReleaseIfUnused(EffectPack *p0)
{
    if ((p0->flags & 0x1) == 0) {
        return;
    }
    if (p0->refCount > 0) {
        return;
    }
    EffectPack_Release(p0, p0->refCount);
    return;
}
