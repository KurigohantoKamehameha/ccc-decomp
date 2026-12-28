#include "game/color5551_funcs.h"

unsigned short Color5551_ToGray(unsigned short color)
{
    unsigned short result;
    if (color == 0x83E0 || color == 0x3E0)
        result = 0;
    else {
        unsigned char y =
            (int)((color & 0x1F) * 0.299f + ((color >> 5) & 0x1F) * 0.587f + ((color >> 10) & 0x1F) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        int a = (color >> 15) & 1;
        // Original bug: shifts the parts as if they had 8 bits, so the color comes out almost black.
        result = (a << 15) | ((cb >> 3) << 10) | ((cg >> 3) << 5) | (cr >> 3);
    }
    return result;
}

unsigned short Color5551_ToSepia(unsigned short color)
{
    unsigned short result;
    if (color == 0x83E0 || color == 0x3E0)
        result = 0;
    else {
        float y = (color & 0x1F) * 0.299f + ((color >> 5) & 0x1F) * 0.587f + ((color >> 10) & 0x1F) * 0.114f;
        unsigned char cr = (int)(y * (240.0f / 255.0f));
        unsigned char cg = (int)(y * (200.0f / 255.0f));
        unsigned char cb = (int)(y * (145.0f / 255.0f));
        // Same mistake as in Color5551_ToGray.
        result = (((color >> 15) & 1) << 15) | ((cb >> 3) << 10) | ((cg >> 3) << 5) | (cr >> 3);
    }
    return result;
}
