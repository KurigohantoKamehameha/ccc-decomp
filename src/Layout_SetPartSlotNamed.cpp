#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_SetPartSlotNamed(Layout *layout, const char *name, int image, int index)
{
    return Layout_SetPartSlot(layout, Layout_FindPart(layout, name), image, index);
}
