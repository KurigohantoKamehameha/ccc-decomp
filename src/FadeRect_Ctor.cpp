#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"

extern "C" {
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
}
