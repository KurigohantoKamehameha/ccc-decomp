#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"

int EffectSystem_IsAlive(int effect)
{
    return EffectLists_Contains(effect);
}
