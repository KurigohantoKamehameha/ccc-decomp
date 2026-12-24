#include "game/battle_digits.h"
#include "game/battle_hud_funcs.h"
#include "game/digits_funcs.h"

extern "C" {
void BattleHud_DrawFiveDigits(int value, int origin, int y, unsigned int color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 99999);
    int digits[5] = {0};
    unsigned char visible[5] = {0, 0, 0, 0, 0};
    Digits_Split5(value, digits);
    int base = 0x1340016;
    int x = origin - 48;
    if (prefix)
        BattleHud_DrawSprite(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 5; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 4) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 12;
    }
}
}
