#include "game/battle_digits.h"
#include "game/battle_hud_funcs.h"
#include "game/digits_funcs.h"

extern "C" {
void BattleHud_DrawSevenDigits(int value, int origin, int y, unsigned int color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 9999999);
    int digits[7] = {0};
    unsigned char visible[7] = {0, 0, 0, 0, 0, 0, 0};
    Digits_Split7(value, digits);
    int base = 0x1340016;
    int x = origin - 66;
    if (prefix)
        BattleHud_DrawSprite(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 7; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 6) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 11;
    }
}
}
