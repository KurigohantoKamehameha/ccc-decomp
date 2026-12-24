#include "game/layout_funcs.h"
#include "game/layout_bind_funcs.h"

LayoutBind *LayoutBind_Ctor(LayoutBind *layoutBind)
{
    layoutBind->first = -1;
    layoutBind->second = -1;
    layoutBind->kind = -1;
    return layoutBind;
}
