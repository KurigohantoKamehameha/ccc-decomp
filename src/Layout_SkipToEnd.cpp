#include "game/layout_funcs.h"

extern "C" void Layout_SkipToEnd(Layout *l)
{
    if (!l->mob)
        return;
    Mob_SetTime(l->mob, -1);
}
