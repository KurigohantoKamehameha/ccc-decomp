#include "game/layout_funcs.h"

extern "C" int Layout_SetPart(Layout *layout, int part, int image)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPart(layout, part, image);
}
