#include "game/color.h"

extern "C" {
Rgba Color8888_ToGray(Rgba color)
{
    if (color.r == 0 && color.g == 0xFF && color.b == 0) {
        *(unsigned int *)&color = 0;
        return color;
    }
    color.b = color.g = color.r = (int)(color.r * 0.299f + color.g * 0.587f + color.b * 0.114f);
    return color;
}

Rgba Color8888_ToSepia(Rgba color)
{
    if (color.r == 0 && color.g == 0xFF && color.b == 0) {
        *(unsigned int *)&color = 0;
        return color;
    }
    float y = color.r * 0.299f + color.g * 0.587f + color.b * 0.114f;
    color.r = (int)(y * (240.0f / 255.0f));
    color.g = (int)(y * (200.0f / 255.0f));
    color.b = (int)(y * (145.0f / 255.0f));
    return color;
}
}
