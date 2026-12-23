#include "game/layout_funcs.h"

extern "C" int Layout_SetPartSlot(Layout *l, int part, int image, int index)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPartSlot(l, part, image, index);
}
