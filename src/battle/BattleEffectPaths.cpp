#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern void __vec_new(void *, int, int, BattleEffectPath *(*)(BattleEffectPath *));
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
    BattleEffectPath_Set(&paths->first, (int)name, (int)s_pak);
}

void BattleEffectPaths_SetVs(BattleEffectPaths *paths, const char *name)
{
    BattleEffectPath_Set(&paths->second, (int)name, (int)s_pak);
}

void BattleEffectPaths_SetUnit(BattleEffectPaths *battleEffectPaths, int p1, int p2)
{
    int p0 = (int)battleEffectPaths;
    if (p2 < 0) {
        return;
    }
    if ((p2 < 4) == 0) {
        return;
    }
    BattleEffectPath_Set((BattleEffectPath *)((p0 + (p2 << 7)) + 256), p1, (int)(&s_pak));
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

struct S {
    char pad[0x40];
    char v[4];
};

const char *BattleEffectPaths_GetCommonPak(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}

struct GetVsPakView {
    char pad[0xC0];
    char v[4];
};

void *BattleEffectPaths_GetVsPak(void *sArg)
{
    GetVsPakView *getVsPak = (GetVsPakView *)sArg;
    return getVsPak->v;
}
