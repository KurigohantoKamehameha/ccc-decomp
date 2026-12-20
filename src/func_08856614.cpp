#include "game/battle_digits.h"

extern "C" {
void func_08854E28(int, int *);

void func_08856614(int value, int origin, int y, unsigned color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 9999999);
    int digits[7] = {0};
    unsigned char visible[7] = {0, 0, 0, 0, 0, 0, 0};
    func_08854E28(value, digits);
    int base = 0x1340016;
    int x = origin - 66;
    if (prefix) func_08854B0C(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 7; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0) show = 1;
        } else if (i == 6) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show) func_08854B0C(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 11;
    }
}
}
