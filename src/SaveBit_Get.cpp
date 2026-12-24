extern "C" {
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
}
