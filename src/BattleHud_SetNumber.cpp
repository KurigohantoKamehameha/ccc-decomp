#include "game/layout.h"
#include "game/battle_hud_funcs.h"
#include "game/digits_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
void BattleHud_SetNumber(Layout *display, int value, int base)
{
    int digits[5];
    unsigned char visible[5];
    for (int i = 0; i < 5; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split5(value, digits);
    for (int i = 0; i < 5; ++i) {
        int show = 0;
        if (i == 0) {
            if (digits[i] > 0)
                show = 1;
        } else if (i == 4) {
            show = 1;
        } else if (digits[i] > 0 || visible[i - 1]) {
            show = 1;
        }
        if (show) {
            int sprite = base + digits[i];
            visible[i] = 1;
            Layout_ShowPart(display, (int)(void *)(4 - i), 1);
            Layout_SetPart(display, 4 - i, sprite);
        } else {
            Layout_ShowPart(display, (int)(void *)(4 - i), 0);
        }
    }
}
}
