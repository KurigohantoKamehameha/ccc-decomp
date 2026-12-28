#include "game/color565_funcs.h"

unsigned short Color565_ToGray(unsigned short color)
{
    unsigned short result;
    if (color == 0x7E0)
        result = 0;
    else {
        unsigned char y =
            (int)((color & 0x1F) * 0.299f + ((color >> 5) & 0x3F) * 0.587f + ((color >> 11) & 0x1F) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        // Original bug: shifts the parts as if they had 8 bits, so the color comes out almost black.
        result = ((cb >> 3) << 11) | ((cg >> 2) << 5) | (cr >> 3);
    }
    return result;
}

unsigned short Color565_ToSepia(unsigned short color)
{
    unsigned short result;
    if (color == 0x7E0)
        result = 0;
    else {
        float y = (color & 0x1F) * 0.299f + ((color >> 5) & 0x3F) * 0.587f + ((color >> 11) & 0x1F) * 0.114f;
        unsigned char cr = (int)(y * (240.0f / 255.0f));
        unsigned char cg = (int)(y * (200.0f / 255.0f));
        unsigned char cb = (int)(y * (145.0f / 255.0f));
        // Same mistake as in Color565_ToGray.
        result = ((cb >> 3) << 11) | ((cg >> 2) << 5) | (cr >> 3);
    }
    return result;
}
