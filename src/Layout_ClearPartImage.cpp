#include "game/layout_funcs.h"

extern "C" int Layout_ClearPartImage(Layout *l, int part)
{
    if (part < 0)
        return 0;
    Layout_SetMobPartImage(l, part, -1);
    return 1;
}
