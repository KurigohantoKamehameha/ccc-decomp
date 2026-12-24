#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_SetPartImageNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPartImage(layout, Layout_FindPart(layout, name), image);
}
