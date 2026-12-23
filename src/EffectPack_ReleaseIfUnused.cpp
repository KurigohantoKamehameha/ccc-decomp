#include "game/effect_pack.h"

extern "C" int EffectPack_Release(EffectPack*, int);
extern "C" void EffectPack_ReleaseIfUnused(EffectPack* p0){ if ((p0->f18 & 0x1) == 0) { return; } if (p0->f1C > 0) { return; } EffectPack_Release(p0, p0->f1C); return; }
