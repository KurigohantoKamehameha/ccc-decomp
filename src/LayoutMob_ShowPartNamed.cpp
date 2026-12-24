#include "game/mob.h"

extern "C" int LayoutMob_FindPart(Mob *, int);
extern "C" void LayoutMob_ShowPart(Mob *, int, unsigned char);

extern "C" void LayoutMob_ShowPartNamed(Mob *mob, int id, unsigned char on)
{
    LayoutMob_ShowPart(mob, LayoutMob_FindPart(mob, id), on);
}
