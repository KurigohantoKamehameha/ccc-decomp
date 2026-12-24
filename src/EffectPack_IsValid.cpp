#include "game/effect_pack_funcs.h"

struct S1;

struct S1 {
    char pad0[0x4];
    unsigned short version;
};

int EffectPack_IsValid(int p0, Chunk *p1)
{
    if (((S1 *)p1) == 0) {
        return 0;
    }
    int r0 = EffectPack_IsMagicValid((S1 *)p1);
    if (r0 == 0) {
        return 0;
    }
    if (((S1 *)p1)->version != 0x64) {
        return 0;
    }
    return 0x1;
}
