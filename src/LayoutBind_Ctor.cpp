#include "game/layout_funcs.h"

extern "C" LayoutBind *LayoutBind_Ctor(LayoutBind *layoutBind)
{
    layoutBind->first = -1;
    layoutBind->second = -1;
    layoutBind->kind = -1;
    return layoutBind;
}
