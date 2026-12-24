#include "game/battle_hud.h"

extern "C" void BattleHud_ShowTurnCount(BattleHud *hud)
{
    hud->turnCountVisible = 1;
}
