#include "game/layout_funcs.h"

extern "C" int Layout_GetPartImage(Layout *l, int part, int *image)
{
    if (part < 0)
        return 0;
    return LayoutMob_GetPartImage(l->mob, part, image);
}
