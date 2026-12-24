#include "game/battle_effect_paths.h"

extern "C" unsigned strlen(const char *);

extern "C" char *BattleEffectPaths_GetUnit(BattleEffectPaths *paths, int index)
{
    if (index >= 0 && index < 4) {
        BattleEffectPath *entries = paths->entries;
        char *name = entries[index].name;
        if (name && strlen(name))
            return name;
    }
    return 0;
}
