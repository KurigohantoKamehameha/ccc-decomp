#include "game/save.h"
#include "game/save_bit_funcs.h"

int SaveBit_Get(int charaIndex, int bitIndex, int row)
{
    SaveCharaBits *bits = &g_Save.charaBits[charaIndex];
    int wordIndex = bitIndex / 32;
    int shift;
    if (wordIndex < 0 || wordIndex >= 2 || row < 0 || row >= 0xA0)
        return 0;
    shift = bitIndex % 32;
    return bits->bits[row * 2 + wordIndex] & (1 << shift);
}

void SaveBit_Set(int charaIndex, int bitIndex, int row)
{
    SaveCharaBits *bits;
    int wordIndex, shift;
    if (charaIndex == -1)
        return;
    bits = &g_Save.charaBits[charaIndex];
    wordIndex = bitIndex / 32;
    if (wordIndex < 0 || wordIndex >= 2 || row < 0 || row >= 0xA0)
        return;
    shift = bitIndex % 32;
    bits->bits[row * 2 + wordIndex] |= 1 << shift;
}
