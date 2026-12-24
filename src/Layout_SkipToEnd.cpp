#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_SkipToEnd(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_SetTime(layout->mob, -1);
}
