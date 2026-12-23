#include "game/battle_effect_paths.h"

extern "C" char D_089B0910[];
extern "C" int BattleEffectPath_Set(BattleEffectPath *, const char *, const char *);

extern "C" int BattleEffectPaths_SetCommon(BattleEffectPaths *paths, const char *name)
{
    return BattleEffectPath_Set(&paths->first, name, D_089B0910);
}
