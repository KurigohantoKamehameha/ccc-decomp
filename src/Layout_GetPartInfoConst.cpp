#include "game/layout_funcs.h"

extern "C" LayoutPart *Layout_GetPartInfoConst(Layout *l, int part)
{
    LayoutPart *parts = l->parts;
    if (parts && part >= 0 && part < l->partCount)
        return parts + part;
    return 0;
}
