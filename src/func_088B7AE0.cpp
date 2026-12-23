#include "game/layout_funcs.h"

extern "C" void func_088B7AE0(Layout *l, const char *name, LayoutColor rgb)
{
    func_088B7A6C(l, Layout_FindPart(l, name), rgb);
}
