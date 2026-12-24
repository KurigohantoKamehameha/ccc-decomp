#include "game/battle_effect_paths.h"

extern "C" int BattleEffectPaths_GetVsPak(void *);
extern "C" int Pak_Release(int);

extern "C" int BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader)
{
    int r0 = BattleEffectPaths_GetVsPak(((char *)&loader->paths));
    int r1 = Pak_Release(r0);
    return r1;
}
