#include "game/battle_effect_paths.h"

extern const char D_089B0934[1], D_089B094C[1], D_089B0964[1];
extern const char *Chara_GetSlot(int);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern int BattleEffectPaths_SetCommon(BattleEffectPaths *, const char *);
extern void BattleEffectPaths_SetUnit(BattleEffectPaths *, const char *, int);

static inline int IsPlayer(int id)
{
    if (id == 0 || id == 1) {
        int matches = 1;
        return matches;
    }
    return 0;
}

static inline int IsServant(int id)
{
    if (id == 17 || id == 18 || id == 19 || id == 20) {
        int matches = 1;
        return matches;
    }
    return 0;
}

static inline int IsSpecial(int id)
{
    if (id == 2 || id == 3 || id == 4 || id == 11 || id == 152) {
        int matches = 1;
        return matches;
    }
    return 0;
}

static inline int SupportsVariant(int id)
{
    if (IsPlayer(id)) return 1;
    if (IsServant(id)) return 1;
    if (IsSpecial(id)) return 1;
    return 0;
}

void BattleEffectLoader_StartLoad(BattleEffectLoader *loader)
{
    char path[64];
    int i;
    loader->state = 0;
    BattleEffectPaths *paths = &loader->paths;
    BattleEffectPaths_SetCommon(paths, D_089B0934);
    for (i = 0; i < 4; ++i) {
        int id = loader->f8[i];
        if (id < 0) continue;
        const char *name = Chara_GetSlot(id);
        if (!name) continue;
        int variant = loader->f58[i];
        memset(path, 0, sizeof(path));
        if (SupportsVariant(id) && variant >= 0)
            sprintf(path, D_089B094C, name, variant);
        else
            sprintf(path, D_089B0964, name);
        BattleEffectPaths_SetUnit(paths, path, i);
    }
}
