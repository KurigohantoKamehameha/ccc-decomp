#include "game/battle_effect_paths.h"
#include "game/battle_effect_paths_funcs.h"

BattleEffectPath *BattleEffectPaths_GetVsPath(BattleEffectPaths *paths)
{
    return &paths->second;
}
