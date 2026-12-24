#include "game/battle_digits.h"
#include "game/battle_hud_funcs.h"
#include "game/digits_funcs.h"

extern "C" {
void BattleHud_DrawFourDigits(int value, int origin, int y, unsigned int color, int priority)
{
    value = ClampDisplayValue(value, 0, 9999);
    int digits[4] = {0};
    unsigned char visible[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split4(value, digits);
    int base = 0x1340016;
    int x = origin - 33;
    for (int i = 0; i < 4; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 3) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, priority, 1, 1);
        visible[i] = show;
        x += 11;
    }
}
}
