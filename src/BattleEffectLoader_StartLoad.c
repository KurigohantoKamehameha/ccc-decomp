#include "game/battle_effect_paths.h"

extern const char s_pack_0000_btl_cmn_eft[1], s_pack_0001_btl_s_d_mot[1], s_pack_0001_btl_s_mot[1];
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
    if (IsPlayer(id))
        return 1;
    if (IsServant(id))
        return 1;
    if (IsSpecial(id))
        return 1;
    return 0;
}

void BattleEffectLoader_StartLoad(BattleEffectLoader *loader)
{
    char path[64];
    int i;
    loader->state = 0;
    BattleEffectPaths *paths = &loader->paths;
    BattleEffectPaths_SetCommon(paths, s_pack_0000_btl_cmn_eft);
    for (i = 0; i < 4; ++i) {
        int id = loader->unitIds[i];
        if (id < 0)
            continue;
        const char *name = Chara_GetSlot(id);
        if (!name)
            continue;
        int variant = loader->unitVariants[i];
        memset(path, 0, sizeof(path));
        if (SupportsVariant(id) && variant >= 0)
            sprintf(path, s_pack_0001_btl_s_d_mot, name, variant);
        else
            sprintf(path, s_pack_0001_btl_s_mot, name);
        BattleEffectPaths_SetUnit(paths, path, i);
    }
}
