#include "game/color565_funcs.h"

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

unsigned short Color565_ToSepia(unsigned short c)
{
    unsigned short r;
    if (c == 0x7E0)
        r = 0;
    else {
        float y = (c & 0x1F) * 0.299f + ((c >> 5) & 0x3F) * 0.587f + ((c >> 11) & 0x1F) * 0.114f;
        unsigned char cr = (int)(y * (240.0f / 255.0f));
        unsigned char cg = (int)(y * (200.0f / 255.0f));
        unsigned char cb = (int)(y * (145.0f / 255.0f));
        r = ((cb >> 3) << 11) | ((cg >> 2) << 5) | (cr >> 3);
    }
    return r;
}
