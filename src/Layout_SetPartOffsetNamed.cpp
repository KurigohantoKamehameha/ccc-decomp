#include "game/layout_funcs.h"

extern "C" int Layout_SetPartOffsetNamed(Layout *l, const char *name, const Vec2 *offset)
{
    int part = Layout_FindPart(l, name);
    if (part < 0)
        return 0;
    return Layout_SetPartOffset(l, part, offset);
}
