#include "game/mob.h"

#include "game/layout_mob_funcs.h"
#include "game/layout_funcs.h"

bool LayoutMob_ShowPartNamed(Mob *mob, int id, bool on)
{
    return LayoutMob_ShowPart(mob, (void *)LayoutMob_FindPart(mob, (const char *)id), on);
}
