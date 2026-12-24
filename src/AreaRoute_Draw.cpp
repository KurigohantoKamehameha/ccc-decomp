#include "game/area_route.h"
#include "game/mob.h"
extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void AreaRoute_Draw(AreaRoute *areaRoute)
{
    if (areaRoute->state == 10)
        Mob_Draw(((struct Mob *)areaRoute->mob)->layout, 0.0f, 0.0f, 0);
}
