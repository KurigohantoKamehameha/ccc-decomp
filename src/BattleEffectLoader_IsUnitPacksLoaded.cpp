#include "game/battle_effect_paths.h"
#include "game/battle_effect_loader_funcs.h"

int BattleEffectLoader_IsUnitPacksLoaded(BattleEffectLoader *loader)
{
    return ((unsigned int)(loader->state ^ 4) < 1);
}
