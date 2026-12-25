#include "game/save.h"
#include "game/save_bit_funcs.h"

int SaveBit_Get(int a, int b, int c)
{
    SaveCharaBits *r = &g_Save.charaBits[a];
    int w = b / 32;
    int s;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0)
        return 0;
    s = b % 32;
    return r->bits[c * 2 + w] & (1 << s);
}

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
