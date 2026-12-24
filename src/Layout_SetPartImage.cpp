#include "game/layout_funcs.h"

extern "C" int Layout_SetPartImage(Layout *layout, int part, int image)
{
    if (part < 0)
        return 0;
    Layout_SetMobPartImage(layout, part, image);
    return 1;
}
