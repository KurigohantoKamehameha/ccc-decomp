#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

void BattleHud_DrawEven(BattleHud *hud)
{
    if (!(hud->evenVisible == 0)) {
        Layout_Draw(&hud->evenLayout);
    }
}
