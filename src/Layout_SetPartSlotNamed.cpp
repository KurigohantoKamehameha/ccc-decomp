#include "game/layout_funcs.h"

extern "C" int Layout_SetPartSlotNamed(Layout *layout, const char *name, int image, int index)
{
    return Layout_SetPartSlot(layout, Layout_FindPart(layout, name), image, index);
}
