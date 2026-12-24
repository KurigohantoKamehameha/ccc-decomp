#include "game/battle_hud_funcs.h"

extern "C" int BattleEffect_RequestVs();

int BattleHud_RequestVs(void)
{
    return BattleEffect_RequestVs();
}
