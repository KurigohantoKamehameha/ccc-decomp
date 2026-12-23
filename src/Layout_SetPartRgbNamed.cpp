#include "game/layout_funcs.h"

extern "C" void Layout_SetPartRgbNamed(Layout *l, const char *name, LayoutColor rgb)
{
    Layout_SetPartRgb(l, Layout_FindPart(l, name), rgb);
}
