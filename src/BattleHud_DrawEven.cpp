#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Draw(void *, int);

extern "C" void BattleHud_DrawEven(BattleHud *hud)
{
    if (!(hud->evenVisible == 0)) {
        Layout_Draw(((char *)&hud->evenLayout), hud->evenVisible);
    }
}
