#include "game/layout_funcs.h"

extern "C" int Layout_SetPartOffsetNamed(Layout *layout, const char *name, const Vec2 *offset)
{
    int part = Layout_FindPart(layout, name);
    if (part < 0)
        return 0;
    return Layout_SetPartOffset(layout, part, offset);
}
