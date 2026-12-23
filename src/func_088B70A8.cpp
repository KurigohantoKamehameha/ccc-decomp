#include "game/layout_funcs.h"

extern "C" int func_088B70A8(Layout *l, const char *name)
{
    return func_088B705C(l, Layout_FindPart(l, name));
}
