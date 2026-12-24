#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths_funcs.h"

extern "C" char s_pak[];

void BattleEffectPaths_SetVs(BattleEffectPaths *paths, const char *name)
{
    BattleEffectPath_Set(&paths->second, (int)name, (int)s_pak);
}
