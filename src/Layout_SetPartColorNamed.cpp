#include "game/layout_funcs.h"

extern "C" void Layout_SetPartColorNamed(Layout *layout, const char *name, LayoutColor color)
{
    Layout_SetPartColor(layout, Layout_FindPart(layout, name), color);
}
