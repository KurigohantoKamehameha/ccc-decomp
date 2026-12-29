#include "game/battle_effect_paths.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleEffectLoader_ReleaseHouguFields(BattleEffectLoader *loader)
{
    int i;
    for (i = 1; i < 3; i++) {
        if (loader->fields[i])
            FieldMap_ReleasePak(loader->fields[i]);
    }
}

#ifdef __cplusplus
}
#endif
