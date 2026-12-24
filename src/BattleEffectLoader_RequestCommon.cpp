#include "game/battle_effect_paths.h"

extern "C" int BattleEffectPaths_GetCommon(void *);
extern "C" int Pak_Request(int, int, int, int, int);

extern "C" int BattleEffectLoader_RequestCommon(BattleEffectLoader *loader)
{
    int r0 = BattleEffectPaths_GetCommon(((char *)&loader->paths));
    int r1 = Pak_Request(r0, 0, -1, 0, 0);
    return r1;
}
