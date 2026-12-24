#include "game/layout_funcs.h"

extern "C" LayoutColor Layout_GetPartColorNamed(Layout *layout, const char *name)
{
    return Layout_GetPartColor(layout, Layout_FindPart(layout, name));
}
