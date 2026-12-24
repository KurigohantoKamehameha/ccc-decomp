#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

void BattleHud_ShowExtraAttack(BattleHud *hud)
{
    hud->evenVisible = 2;
    Layout_PlayMotion(&hud->evenLayout, 0x15, 1, 0);
    Layout_Update(&hud->evenLayout);
}
