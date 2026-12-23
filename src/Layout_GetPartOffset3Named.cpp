#include "game/layout_funcs.h"

extern "C" int Layout_GetPartOffset3Named(Layout *l, const char *name, Vec3W *offset)
{
    return Layout_GetPartOffset3(l, Layout_FindPart(l, name), offset);
}
