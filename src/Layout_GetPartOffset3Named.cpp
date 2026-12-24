#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_GetPartOffset3Named(Layout *layout, const char *name, Vec3W *offset)
{
    return Layout_GetPartOffset3(layout, Layout_FindPart(layout, name), offset);
}
