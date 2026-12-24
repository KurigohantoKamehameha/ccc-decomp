#include "game/battle_effect_loader_funcs.h"

extern "C" int Pak_PendingCount(int);

int BattleEffectLoader_IsVsLoaded(int a)
{
    if (!Pak_PendingCount(a))
        return 1;
    return 0;
}
