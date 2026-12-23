#include "game/layout_funcs.h"

extern "C" int func_088B7334(Layout *l, const char *name, Vec3W *offset)
{
    return func_088B7374(l, Layout_FindPart(l, name), offset);
}
