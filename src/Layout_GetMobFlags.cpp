#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" int Layout_GetMobFlags(Layout *layout)
{
    return Mob_GetFlags(layout->mob);
}
