#include "game/battle_hud_funcs.h"

extern "C" int BattleEffect_RequestVs();

void BattleHud_RequestVs(void)
{
    BattleEffect_RequestVs();
}
