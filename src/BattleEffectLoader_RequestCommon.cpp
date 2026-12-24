#include "game/battle_effect_paths.h"

extern "C" int BattleEffectPaths_GetCommon(void *);
extern "C" int Pak_Request(int, int, int, int, int);

extern "C" void BattleEffectLoader_RequestCommon(BattleEffectLoader *loader)
{
    int r0 = BattleEffectPaths_GetCommon(((char *)&loader->paths));
    Pak_Request(r0, 0, -1, 0, 0);
}
