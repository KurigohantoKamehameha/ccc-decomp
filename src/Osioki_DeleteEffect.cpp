#include "game/effect_funcs.h"
#include "game/osioki_funcs.h"

struct S1 {
    char pad0[0x92C];
    int effect;
};

void Osioki_DeleteEffect(Osioki *osioki)
{
    S1 *p0 = (S1 *)osioki;
    if (p0->effect == 0) {
        return;
    }
    Effect_RequestEnd((Effect *)p0->effect);
    p0->effect = 0;
}
