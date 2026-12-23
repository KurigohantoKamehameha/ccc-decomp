#include "game/layout_funcs.h"

extern "C" int Layout_SetPartImage(Layout *l, int part, int image)
{
    if (part < 0)
        return 0;
    Layout_SetMobPartImage(l, part, image);
    return 1;
}
