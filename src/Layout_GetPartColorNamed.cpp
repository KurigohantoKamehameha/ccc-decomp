#include "game/layout_funcs.h"

extern "C" LayoutColor Layout_GetPartColorNamed(Layout *l, const char *name)
{
    return Layout_GetPartColor(l, Layout_FindPart(l, name));
}
