#include "game/layout_funcs.h"

extern "C" void Layout_SetPartAlphaNamed(Layout *layout, const char *name, LayoutColor alpha)
{
    Layout_SetPartAlpha(layout, Layout_FindPart(layout, name), alpha);
}
