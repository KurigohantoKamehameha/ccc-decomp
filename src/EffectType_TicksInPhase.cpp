#include "game/effect_type_funcs.h"

extern "C" {
int EffectType_TicksInPhase(int a, unsigned char b)
{
    int r = 0;
    if ((a == 3 || a == 0) && b)
        r = 1;
    else if ((a == 1 || a == 2) && !b)
        r = 1;
    return r;
}
}
