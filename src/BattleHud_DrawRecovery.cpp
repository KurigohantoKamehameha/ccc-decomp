#include "game/battle_hud.h"
#include "game/layout_funcs.h"

void BattleHud_DrawRecovery(BattleHud *hud)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (hud->recoveryMarkers[i].on) {
            Layout_Draw(&hud->recoveryLayouts[i]);
        }
    }
}
