#include "game/layout_funcs.h"

extern "C" int func_088B7120(Layout *l, const char *name, int image)
{
    return func_088B70D8(l, Layout_FindPart(l, name), image);
}
