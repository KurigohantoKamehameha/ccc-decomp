#include "game/battle_digits.h"

extern "C" {
void func_08854D48(int, int *);

void func_08856420(int value, int origin, int y, unsigned color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 99999);
    int digits[5] = {0};
    unsigned char visible[5] = {0, 0, 0, 0, 0};
    func_08854D48(value, digits);
    int base = 0x1340016;
    int x = origin - 48;
    if (prefix) func_08854B0C(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 5; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0) show = 1;
        } else if (i == 4) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show) func_08854B0C(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 12;
    }
}
}
