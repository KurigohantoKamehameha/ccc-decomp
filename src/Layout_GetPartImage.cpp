#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"

extern "C" int Layout_GetPartImage(Layout *layout, int part, int *image)
{
    if (part < 0)
        return 0;
    return LayoutMob_GetPartImage(layout->mob, part, image);
}
