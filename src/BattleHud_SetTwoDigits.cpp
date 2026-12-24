#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"

extern "C" LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPartColorNamed(Layout *, const char *, LayoutColor);
extern "C" void Layout_SetPartNamed(Layout *, const char *, const char *);

void BattleHud_SetTwoDigits(BattleHud *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->resultLayout;
    LayoutColor color = Layout_GetPartColorNamed(layout, ones);
    int high = value / 10;
    Layout_SetPartNamed(layout, tens, (const char *)(0x1340038 + high));
    LayoutColor highColor = color;
    if (high == 0) {
        highColor = Layout_GetPartColorNamed(layout, tens);
    }
    Layout_SetPartColorNamed(layout, tens, highColor);
    int low = value % 10;
    Layout_SetPartNamed(layout, ones, (const char *)(0x1340038 + low));
    LayoutColor lowColor = color;
    if (low == 0) {
        lowColor = Layout_GetPartColorNamed(layout, ones);
    }
    Layout_SetPartColorNamed(layout, ones, lowColor);
}
