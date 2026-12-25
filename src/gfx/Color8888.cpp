#include "game/color.h"

extern "C" {
extern Rgba Color8888_ToGray(Rgba c)
{
    if (c.r == 0 && c.g == 0xFF && c.b == 0) {
        *(unsigned int *)&c = 0;
        return c;
    }
    c.b = c.g = c.r = (int)(c.r * 0.299f + c.g * 0.587f + c.b * 0.114f);
    return c;
}

extern Rgba Color8888_ToSepia(Rgba c)
{
    if (c.r == 0 && c.g == 0xFF && c.b == 0) {
        *(unsigned int *)&c = 0;
        return c;
    }
    float y = c.r * 0.299f + c.g * 0.587f + c.b * 0.114f;
    c.r = (int)(y * (240.0f / 255.0f));
    c.g = (int)(y * (200.0f / 255.0f));
    c.b = (int)(y * (145.0f / 255.0f));
    return c;
}
}
