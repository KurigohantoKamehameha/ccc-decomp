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
        int duration = rect->duration;
        float progress = 1.0f;
        LayoutColor *shown = &rect->color;
        LayoutColor *base = &rect->base;
        if (duration >= 0) {
            float durationF = (float)duration;
            if (++rect->frame > duration)
                rect->frame = duration;
            progress = (float)rect->frame / durationF;
        }
        *shown = *base;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * progress);
    } else if (flags & FADE_RECT_OUT) {
        int duration = rect->duration;
        float progress = 0.0f;
        LayoutColor *shown = &rect->color;
        LayoutColor *base = &rect->base;
        if (duration >= 0) {
            float durationF = (float)duration;
            if (--rect->frame < 0) {
                rect->frame = 0;
                rect->flags = flags & ~FADE_RECT_OUT;
            }
            progress = (float)rect->frame / durationF;
        }
        *shown = *base;
        rect->color.rgba[3] = (unsigned char)(int)((float)rect->color.rgba[3] * progress);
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

void FadeRect_SetRect(void *fadeArg, const Rect *rect)
{
    T *fade = (T *)fadeArg;
    const T *source = (const T *)rect;
    *fade = *source;
}

void FadeRect_SetDuration(FadeRect *rect, int layer)
{
    rect->layer = layer;
}
