#include "game/layout_funcs.h"

extern "C" void Layout_SetPartAlphaNamed(Layout *l, const char *name, LayoutColor alpha)
{
    Layout_SetPartAlpha(l, Layout_FindPart(l, name), alpha);
}
