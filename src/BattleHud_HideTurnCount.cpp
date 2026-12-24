#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"

void BattleHud_HideTurnCount(BattleHud *hud)
{
    hud->turnCountVisible = 0;
}
