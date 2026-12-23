#include "game/layout_funcs.h"

extern "C" LayoutBind *LayoutBind_Ctor(LayoutBind *b)
{
    b->first = -1;
    b->second = -1;
    b->kind = -1;
    return b;
}
