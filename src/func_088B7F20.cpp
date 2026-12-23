#include "game/layout_funcs.h"

extern "C" void func_088B7F20(Layout *l, const char *name, int step)
{
    func_088B7ECC(l, Layout_FindPart(l, name), step);
}
