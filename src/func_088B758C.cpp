#include "game/layout_funcs.h"

extern "C" void func_088B758C(Layout *l, const char *name, unsigned int flags)
{
    func_088B74E4(l, Layout_FindPart(l, name), flags);
}
