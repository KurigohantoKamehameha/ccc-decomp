#include "game/area_route.h"
#include "game/mob.h"
#include "game/area_route_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

void AreaRoute_Draw(AreaRoute *areaRoute)
{
    if (areaRoute->state == 10)
        Mob_Draw(((struct Mob *)areaRoute->mob)->layout, 0.0f, 0.0f, 0);
}
