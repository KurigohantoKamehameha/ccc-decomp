#include "game/layout_funcs.h"

extern "C" LayoutPart *Layout_GetPartInfoConst(Layout *layout, int part)
{
    LayoutPart *parts = layout->parts;
    if (parts && part >= 0 && part < layout->partCount)
        return parts + part;
    return 0;
}
