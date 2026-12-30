#include "game/array_funcs.h"
#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char s_pak[];
}

BattleEffectPaths *BattleEffectPaths_Ctor(BattleEffectPaths *paths)
{
    BattleEffectPath_Ctor(&paths->first);
    BattleEffectPath_Ctor(&paths->second);
    __vec_new(paths->entries, 4, sizeof(BattleEffectPath), BattleEffectPath_Ctor);
    return paths;
}

void BattleEffectPaths_SetCommon(BattleEffectPaths *paths, const char *name)
{
    BattleEffectPath_Set(&paths->first, name, s_pak);
}

void BattleEffectPaths_SetVs(BattleEffectPaths *paths, const char *name)
{
    BattleEffectPath_Set(&paths->second, name, s_pak);
}

void BattleEffectPaths_SetUnit(BattleEffectPaths *paths, const char *name, int index)
{
    if (index < 0)
        return;
    if (index >= 4)
        return;
    BattleEffectPath_Set(&paths->entries[index], name, s_pak);
}

BattleEffectPath *BattleEffectPaths_GetCommon(BattleEffectPaths *paths)
{
    return &paths->first;
}

BattleEffectPath *BattleEffectPaths_GetVsPath(BattleEffectPaths *paths)
{
    return &paths->second;
}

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

const char *BattleEffectPaths_GetCommonPak(BattleEffectPaths *paths)
{
    return paths->first.path;
}

char *BattleEffectPaths_GetVsPak(BattleEffectPaths *paths)
{
    return paths->second.path;
}
