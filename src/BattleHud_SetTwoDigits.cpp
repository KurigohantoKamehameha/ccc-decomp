#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" char D_1340038[];
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPartColorNamed(Layout *, const char *, Color);
extern "C" void Layout_SetPartNamed(Layout *, const char *, const char *);

void BattleHud_SetTwoDigits(BattleHud *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->resultLayout;
    Color color = Layout_GetPartColorNamed(layout, ones);
    int high = value / 10;
    Layout_SetPartNamed(layout, tens, D_1340038 + high);
    Color highColor = color;
    if (high == 0) {
        highColor = Layout_GetPartColorNamed(layout, tens);
    }
    Layout_SetPartColorNamed(layout, tens, highColor);
    int low = value % 10;
    Layout_SetPartNamed(layout, ones, D_1340038 + low);
    Color lowColor = color;
    if (low == 0) {
        lowColor = Layout_GetPartColorNamed(layout, ones);
    }
    Layout_SetPartColorNamed(layout, ones, lowColor);
}
