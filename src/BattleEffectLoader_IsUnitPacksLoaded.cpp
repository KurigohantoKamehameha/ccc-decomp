#include "game/battle_effect_paths.h"

extern "C" int BattleEffectLoader_IsUnitPacksLoaded(BattleEffectLoader *loader)
{
    return ((unsigned int)(loader->state ^ 4) < 1);
}
