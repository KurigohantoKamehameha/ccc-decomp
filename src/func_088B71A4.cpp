#include "game/layout_funcs.h"

extern "C" int func_088B71A4(Layout *l, const char *name, int *image)
{
    return func_088B7160(l, Layout_FindPart(l, name), image);
}
