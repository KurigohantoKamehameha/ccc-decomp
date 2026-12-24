#include "game/effect_system_funcs.h"

extern "C" int EffectPackPool_PrepareModels();

void EffectSystem_PrepareModels(void)
{
    EffectPackPool_PrepareModels();
}
