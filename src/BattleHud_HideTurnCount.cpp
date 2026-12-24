#include "game/battle_hud.h"

extern "C" void BattleHud_HideTurnCount(BattleHud *hud)
{
    hud->turnCountVisible = 0;
}
