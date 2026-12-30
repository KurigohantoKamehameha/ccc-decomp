#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"

FadeRect *FadeRect_Ctor(FadeRect *rect, int baseColor, int duration, int layer, int priority)
{
    rect->left = 0.0f;
    rect->top = 0.0f;
    rect->right = 480.0f;
    rect->bottom = 272.0f;
    rect->frame = 0;
    rect->duration = duration;
    rect->flags = 0;
    rect->layer = layer;
    rect->priority = priority;
    rect->color = 0;
    rect->baseColor = baseColor;
    return rect;
}

void FadeRect_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct Rect {
    float left, top, right, bottom;
    LayoutColor color;
    LayoutColor base;
    int frame;
    int duration;
    unsigned int flags;
};

void FadeRect_Update(Rect *rect)
{
    unsigned int flags = rect->flags;
    if (flags & FADE_RECT_IN) {
        int d = rect->duration;
        float t = 1.0f;
        LayoutColor *dst = &rect->color;
        LayoutColor *src = &rect->base;
        if (d >= 0) {
            float fd = (float)d;
            if (++rect->frame > d)
                rect->frame = d;
            t = (float)rect->frame / fd;
        }
        *dst = *src;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * t);
    } else if (flags & FADE_RECT_OUT) {
        int d = rect->duration;
        float t = 0.0f;
        LayoutColor *dst = &rect->color;
        LayoutColor *src = &rect->base;
        if (d >= 0) {
            float fd = (float)d;
            if (--rect->frame < 0) {
                rect->frame = 0;
                rect->flags = flags & ~FADE_RECT_OUT;
            }
            t = (float)rect->frame / fd;
        }
        *dst = *src;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * t);
    }
}

struct Quad {
    TexColorVertex v[4];
};

extern "C" {
extern Quad g_FadeRectQuad;
}

void FadeRect_Draw(FadeRect *rect)
{
    if (rect->flags & (FADE_RECT_IN | FADE_RECT_OUT)) {
        TexColorVertex v[4];
        memcpy(v, &g_FadeRectQuad, sizeof(v));
        v[0].x = rect->left;
        v[0].y = rect->bottom;
        v[1].x = rect->right;
        v[1].y = rect->bottom;
        v[2].x = rect->left;
        v[2].y = rect->top;
        v[3].x = rect->right;
        v[3].y = rect->top;
        for (int i = 0; i < 4; i++)
            v[i].color = rect->color;
        Gfx_DrawPoly(v, 0.0f, 0.0f, 0, 0, -1, rect->layer, rect->priority);
    }
}

void FadeRect_FadeIn(FadeRect *rect)
{
    rect->frame = 0;
    rect->flags = 1;
}

void FadeRect_FadeOut(FadeRect *rect)
{
    rect->flags = 2;
}

struct T {
    float a, b, c, d;
};

void FadeRect_SetRect(void *dArg, const Rect *rect)
{
    T *d = (T *)dArg;
    const T *s = (const T *)rect;
    *d = *s;
}

void FadeRect_SetDuration(FadeRect *rect, int layer)
{
    rect->layer = layer;
}
