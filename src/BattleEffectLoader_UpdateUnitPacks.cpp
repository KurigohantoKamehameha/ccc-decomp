#include "game/battle_effect_paths.h"

extern "C" {
extern void BattleEffect_RequestField(int);
extern char *BattleEffectPaths_GetUnit(BattleEffectPaths *, int);
extern void *BattleMem_New(int, int);
extern void BattleMem_Free(void *);
extern int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *));
extern int Pak_PendingCount(void);

void BattleEffectLoader_UpdateUnitPacks(BattleEffectLoader *loader)
{
    switch (loader->state) {
    case 0: {
        BattleEffect_RequestField(loader->fieldId);
        unsigned flags = 0x10;
        int i = 0;
        for (; i < 4; ++i) {
            char *path = BattleEffectPaths_GetUnit(&loader->paths, i);
            if (path)
                Pak_Request(path, flags, -1, 0, 0);
        }
        ++loader->state;
        break;
    }
    case 1:
        if (!Pak_PendingCount())
            loader->state = 2;
        break;
    case 2:
        if (!Pak_PendingCount()) {
            int i = 0;
            for (; i < 4; ++i) {
                char *path = BattleEffectPaths_GetUnit(&loader->paths, i);
                if (path)
                    Pak_Request(path, 0x40000, -1, BattleMem_New, BattleMem_Free);
            }
            ++loader->state;
        }
        break;
    case 3:
        if (!Pak_PendingCount())
            ++loader->state;
        break;
    case 4:
        break;
    }
}
}
