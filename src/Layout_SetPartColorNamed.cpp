#include "game/layout_funcs.h"

extern "C" void Layout_SetPartColorNamed(Layout *l, const char *name, LayoutColor color)
{
    Layout_SetPartColor(l, Layout_FindPart(l, name), color);
}
