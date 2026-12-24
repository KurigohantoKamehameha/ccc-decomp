extern "C" {
#include "game/save.h"
#include "game/save_bit_funcs.h"

void SaveBit_Set(int a, int b, int c)
{
    SaveCharaBits *r;
    int w, s;
    if (a == -1)
        return;
    r = &g_Save.charaBits[a];
    w = b / 32;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0)
        return;
    s = b % 32;
    r->bits[c * 2 + w] |= 1 << s;
}
}
