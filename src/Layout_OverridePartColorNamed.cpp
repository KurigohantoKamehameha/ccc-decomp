#include "game/layout_funcs.h"

extern "C" void Layout_OverridePartColorNamed(Layout *l, const char *name, LayoutColor target)
{
    Layout_OverridePartColor(l, Layout_FindPart(l, name), target);
}
