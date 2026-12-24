#include "game/battle_effect_paths.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/libc_funcs.h"

char *BattleEffectPaths_GetUnit(BattleEffectPaths *paths, int index)
{
    if (index >= 0 && index < 4) {
        BattleEffectPath *entries = paths->entries;
        char *name = entries[index].name;
        if (name && strlen(name))
            return name;
    }
    return 0;
}
