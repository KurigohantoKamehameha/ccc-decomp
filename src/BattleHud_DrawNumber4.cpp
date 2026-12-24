#include "game/types.h"
#include "game/battle_digits.h"
#include "game/battle_hud_funcs.h"
#include "game/digits_funcs.h"

extern "C" {
union DigitColor {
    unsigned rgba;
    Color channels;
};

void BattleHud_DrawNumber4(int value, int origin, int y, DigitColor input, int priority, int base, int spacing)
{
    int x = (int)((unsigned)origin - 3u * spacing);
    unsigned color = input.rgba;
    if (value >= 10000) {
        for (int i = 0; i < 4; ++i) {
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x1F40056, 0, priority, 1, 1);
            x = (int)((unsigned)x + spacing);
        }
        return;
    }
    value = ClampDisplayValue(value, 0, 9999);
    int digits[4];
    unsigned char visible[4];
    for (int i = 0; i < 4; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split4(value, digits);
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
        DigitColor tint;
        tint.rgba = color;
        if (!show) {
            tint.channels.a = (unsigned char)((float)tint.channels.a / 255.0f * 150.0f);
        }
        BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, tint.rgba, 0, 0, sprite, 0, priority, 1, 1);
        visible[i] = show;
        x = (int)((unsigned)x + spacing);
    }
}
}
