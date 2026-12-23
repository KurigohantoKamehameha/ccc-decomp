#include "game/layout_funcs.h"

extern "C" void func_088B7A2C(Layout *l, const char *name, LayoutColor color)
{
    Layout_SetPartColor(l, Layout_FindPart(l, name), color);
}
