#include "game/layout_funcs.h"

extern "C" void func_088B7E14(Layout *l, const char *name, LayoutColor target)
{
    func_088B7D88(l, Layout_FindPart(l, name), target);
}
