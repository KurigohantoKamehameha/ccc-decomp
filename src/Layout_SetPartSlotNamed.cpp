#include "game/layout_funcs.h"

extern "C" int Layout_SetPartSlotNamed(Layout *l, const char *name, int image, int index)
{
    return Layout_SetPartSlot(l, Layout_FindPart(l, name), image, index);
}
