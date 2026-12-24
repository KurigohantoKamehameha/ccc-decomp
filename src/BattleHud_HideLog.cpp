#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"

void BattleHud_HideLog(BattleHud *hud)
{
    hud->logFadeState = 0;
    hud->logFadeFrame = 0;
    BattleHud_HideLogParts(hud);
    Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
}
