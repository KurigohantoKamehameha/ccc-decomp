#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"

extern "C" {
void LayoutMob_SetPartNamed(Mob *mob, const char *name, const MobPart *task)
{
    if (task) {
        MobPart *p = LayoutMob_GetPartNamed(mob, name);
        if (p)
            *p = *task;
    }
}
}
