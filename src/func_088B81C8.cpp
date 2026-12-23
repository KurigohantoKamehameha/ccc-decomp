#include "game/layout_funcs.h"

extern "C" int func_088B81C8(Layout *l, const char *name)
{
    return func_088B8188(l, Layout_FindPart(l, name));
}
