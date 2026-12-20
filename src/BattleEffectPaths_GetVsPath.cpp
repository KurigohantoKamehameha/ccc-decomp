#include "game/battle_effect_paths.h"

extern "C" BattleEffectPath *BattleEffectPaths_GetVsPath(BattleEffectPaths *paths)
{
    return &paths->second;
}
