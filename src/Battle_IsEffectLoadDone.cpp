#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"

int Battle_IsEffectLoadDone(void)
{
    return BattleEffect_IsUnitPacksLoaded();
}
