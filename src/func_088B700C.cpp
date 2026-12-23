#include "game/layout_funcs.h"

extern "C" int func_088B700C(Layout *l, const char *name, int image, int index)
{
    return func_088B6FB0(l, Layout_FindPart(l, name), image, index);
}
