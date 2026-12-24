#include "game/battle_effect_paths.h"

extern "C" int BattleEffectPaths_GetVsPak(void *);
extern "C" int Pak_Release(int);

extern "C" void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader)
{
    int r0 = BattleEffectPaths_GetVsPak(((char *)&loader->paths));
    Pak_Release(r0);
}
