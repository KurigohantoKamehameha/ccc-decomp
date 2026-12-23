#include "game/layout.h"

typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Counter { char pad[0x180]; Layout layout; };
extern "C" char D_1340038[];
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPartColorNamed(Layout *, const char *, Color);
extern "C" void Layout_SetPartNamed(Layout *, const char *, const char *);
extern "C" void BattleHud_SetTwoDigits(Counter *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->layout;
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
