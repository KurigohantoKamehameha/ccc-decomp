#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths_funcs.h"

extern "C" char s_pak[];

int BattleEffectPaths_SetCommon(BattleEffectPaths *paths, const char *name)
{
    return BattleEffectPath_Set(&paths->first, (int)name, (int)s_pak);
}
