#include "game/mob_layout.h"

extern "C" int Mob_GetPartCount(MobLayout *g)
{
    if (g)
        return g->count;
    return 0;
}
