#include "game/save.h"
#include "game/save_bit_funcs.h"

int SaveBit_Get(int a, int b, int c)
{
    SaveCharaBits *bits = &g_Save.charaBits[a];
    int w = b / 32;
    int s;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0)
        return 0;
    s = b % 32;
    return bits->bits[c * 2 + w] & (1 << s);
}

void SaveBit_Set(int a, int b, int c)
{
    SaveCharaBits *bits;
    int w, s;
    if (a == -1)
        return;
    bits = &g_Save.charaBits[a];
    w = b / 32;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0)
        return;
    s = b % 32;
    bits->bits[c * 2 + w] |= 1 << s;
}
