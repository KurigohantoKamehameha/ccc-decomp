#include "game/battle_hud.h"
#include "game/layout_funcs.h"

void BattleHud_DrawDamage(BattleHud *hud)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (hud->damageMarkers[i].on) {
            Layout_Draw(&hud->damageLayouts[i]);
        }
    }
}
