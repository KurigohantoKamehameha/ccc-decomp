#include "game/fade_rect_funcs.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

struct Rect {
    float left, top, right, bottom;
    Color color;
    Color base;
    int frame;
    int duration;
    unsigned int flags;
};

void FadeRect_Update(Rect *rect)
{
    unsigned int flags = rect->flags;
    if (flags & 1) {
        int d = rect->duration;
        float t = 1.0f;
        Color *dst = &rect->color;
        Color *src = &rect->base;
        if (d >= 0) {
            float fd = (float)d;
            if (++rect->frame > d)
                rect->frame = d;
            t = (float)rect->frame / fd;
        }
        *dst = *src;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * t);
    } else if (flags & 2) {
        int d = rect->duration;
        float t = 0.0f;
        Color *dst = &rect->color;
        Color *src = &rect->base;
        if (d >= 0) {
            float fd = (float)d;
            if (--rect->frame < 0) {
                rect->frame = 0;
                rect->flags = flags & ~2;
            }
            t = (float)rect->frame / fd;
        }
        *dst = *src;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * t);
    }
}
