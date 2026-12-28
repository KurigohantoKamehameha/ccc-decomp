#include "game/color4444_funcs.h"

unsigned short Color4444_ToGray(unsigned short color)
{
    unsigned short result;
    if (color == 0xF0F0 || color == 0xF0)
        result = 0;
    else {
        unsigned char y = (int)((color & 0xF) * 0.299f + ((color >> 4) & 0xF) * 0.587f + ((color >> 8) & 0xF) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        int a = (color >> 12) & 0xF;
        // Original bug: shifts parts of 4 bits as if they had 8, so the color comes out 0.
        result = ((a >> 4) << 12) | ((cb >> 4) << 8) | ((cg >> 4) << 4) | (cr >> 4);
    }
    return result;
}

unsigned short Color4444_ToSepia(unsigned short color)
{
    unsigned short result;
    if (color == 0xF0F0 || color == 0xF0)
        result = 0;
    else {
        float y = (color & 0xF) * 0.299f + ((color >> 4) & 0xF) * 0.587f + ((color >> 8) & 0xF) * 0.114f;
        unsigned char cr = (int)(y * (240.0f / 255.0f));
        unsigned char cg = (int)(y * (200.0f / 255.0f));
        unsigned char cb = (int)(y * (145.0f / 255.0f));
        int a = (color >> 12) & 0xF;
        // Same mistake as in Color4444_ToGray.
        result = ((a >> 4) << 12) | ((cb >> 4) << 8) | ((cg >> 4) << 4) | (cr >> 4);
    }
    return result;
}
