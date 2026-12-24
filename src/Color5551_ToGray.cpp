#include "game/color5551_funcs.h"

extern "C" {
unsigned short Color5551_ToGray(unsigned short c)
{
    unsigned short r;
    if (c == 0x83E0 || c == 0x3E0)
        r = 0;
    else {
        unsigned char y = (int)((c & 0x1F) * 0.299f + ((c >> 5) & 0x1F) * 0.587f + ((c >> 10) & 0x1F) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        int a = (c >> 15) & 1;
        r = (a << 15) | ((cb >> 3) << 10) | ((cg >> 3) << 5) | (cr >> 3);
    }
    return r;
}
}
