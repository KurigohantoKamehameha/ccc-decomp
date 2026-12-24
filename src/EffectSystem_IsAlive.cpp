#include "game/effect_lists_funcs.h"

extern "C" int EffectSystem_IsAlive(int a, int b, int c, int d)
{
    return EffectLists_Contains(a, b, c, d);
}
