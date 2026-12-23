#include "game/layout_funcs.h"

extern "C" LayoutPart *LayoutPart_Ctor(LayoutPart *p)
{
    int none = -1;
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
    p->image = none;
    p->flags = 0;
    p->f24 = none;
    p->alphaStep = 0;
    p->startColor.word = none;
    p->color.word = none;
    p->targetColor.word = none;
    p->maxAlpha = 0xFF;
    p->minAlpha = 0;
    return p;
}
