#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"

MobPart *LayoutMob_GetPart(Mob *mob, int part)
{
    int count = LayoutMob_GetPartCount(mob);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!mob->layout)
        return 0;
    return (MobPart *)mob->layout->tasks + part;
}
