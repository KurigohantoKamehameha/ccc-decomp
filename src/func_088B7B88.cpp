#include "game/layout_funcs.h"

extern "C" void func_088B7B88(Layout *l, const char *name, LayoutColor alpha)
{
    Layout_SetPartAlpha(l, Layout_FindPart(l, name), alpha);
}
