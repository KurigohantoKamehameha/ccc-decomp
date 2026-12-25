#include "game/effect_type_funcs.h"

extern "C" {
int EffectType_TicksInPhase(int type, unsigned char phase)
{
    int result = 0;
    if ((type == 3 || type == 0) && phase)
        result = 1;
    else if ((type == 1 || type == 2) && !phase)
        result = 1;
    return result;
}
}
