#include "game/color565_funcs.h"

extern "C" {
unsigned short Color565_ToGray(unsigned short c)
{
    unsigned short r;
    if (c == 0x7E0)
        r = 0;
    else {
        unsigned char y = (int)((c & 0x1F) * 0.299f + ((c >> 5) & 0x3F) * 0.587f + ((c >> 11) & 0x1F) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        r = ((cb >> 3) << 11) | ((cg >> 2) << 5) | (cr >> 3);
    }
    return r;
}
}
