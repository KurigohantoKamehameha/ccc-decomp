#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_SetPartNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPart(layout, Layout_FindPart(layout, name), image);
}
