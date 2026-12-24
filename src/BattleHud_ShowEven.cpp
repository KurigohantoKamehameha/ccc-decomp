#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

void BattleHud_ShowEven(BattleHud *hud)
{
    hud->evenVisible = 1;
    Layout_PlayMotion(&hud->evenLayout, 1, 1, 0);
    Layout_Update(&hud->evenLayout);
}
