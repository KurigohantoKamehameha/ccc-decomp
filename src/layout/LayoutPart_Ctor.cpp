#include "game/layout_funcs.h"
#include "game/layout_part_funcs.h"

LayoutPart *LayoutPart_Ctor(LayoutPart *layoutPart)
{
    int none = -1;
    layoutPart->x = 0.0f;
    layoutPart->y = 0.0f;
    layoutPart->z = 0.0f;
    layoutPart->image = none;
    layoutPart->flags = 0;
    layoutPart->f24 = none;
    layoutPart->alphaStep = 0;
    layoutPart->startColor.word = none;
    layoutPart->color.word = none;
    layoutPart->targetColor.word = none;
    layoutPart->maxAlpha = 0xFF;
    layoutPart->minAlpha = 0;
    return layoutPart;
}
