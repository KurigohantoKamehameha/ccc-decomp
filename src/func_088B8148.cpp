#include "game/layout_funcs.h"

extern "C" void func_088B8148(Layout *l, const char *name, int priority)
{
    func_088B8108(l, Layout_FindPart(l, name), priority);
}
