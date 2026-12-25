#include "game/color5551_funcs.h"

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

unsigned short Color5551_ToSepia(unsigned short c)
{
    unsigned short r;
    if (c == 0x83E0 || c == 0x3E0)
        r = 0;
    else {
        float y = (c & 0x1F) * 0.299f + ((c >> 5) & 0x1F) * 0.587f + ((c >> 10) & 0x1F) * 0.114f;
        unsigned char cr = (int)(y * (240.0f / 255.0f));
        unsigned char cg = (int)(y * (200.0f / 255.0f));
        unsigned char cb = (int)(y * (145.0f / 255.0f));
        r = (((c >> 15) & 1) << 15) | ((cb >> 3) << 10) | ((cg >> 3) << 5) | (cr >> 3);
    }
    return r;
}
