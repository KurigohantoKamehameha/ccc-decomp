#include "game/layout_funcs.h"

extern "C" int Layout_GetMobFlags(Layout *l)
{
    return Mob_GetFlags(l->mob);
}
