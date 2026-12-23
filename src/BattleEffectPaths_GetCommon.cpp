#include "game/battle_effect_paths.h"

extern "C" BattleEffectPath *BattleEffectPaths_GetCommon(BattleEffectPaths *paths)
{
    return &paths->first;
}
