#include "game/fade_rect.h"

extern "C" {


FadeRect *FadeRect_Ctor(FadeRect *rect, int a, int b, int c, int d)
{
    rect->left = 0.0f;
    rect->top = 0.0f;
    rect->right = 480.0f;
    rect->bottom = 272.0f;
    rect->frame = 0;
    rect->duration = b;
    rect->flags = 0;
    rect->layer = c;
    rect->priority = d;
    rect->color = 0;
    rect->baseColor = a;
    return rect;
}

}
