#include "game/mob.h"
#include "game/area_route.h"
extern "C" int Pak_PendingCount(void);
extern "C" void AreaRoute_LoadAssets(AreaRoute *);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void Mob_Update(Mob *);
extern "C" void Mob_UpdateParts(void *, int, int, int);
extern "C" void AreaRoute_UpdateStub(AreaRoute *);

extern "C" void AreaRoute_Update(AreaRoute *areaRoute)
{
    switch (areaRoute->state) {
    case 0:
        if (Pak_PendingCount())
            return;
        AreaRoute_LoadAssets(areaRoute);
        areaRoute->state = 10;
    case 10:
        switch (areaRoute->step) {
        case 10:
            Mob_Play(((Mob *)areaRoute->mob), -1, 0, 0);
            areaRoute->step = 11;
            break;
        case 11:
            break;
        case 12:
            Mob_Play(((Mob *)areaRoute->mob), -1, 1, 0);
            areaRoute->step = 13;
            break;
        case 13:
            if (((Mob *)areaRoute->mob)->flags & 2) {
                areaRoute->done = 1;
                areaRoute->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)areaRoute->mob));
        Mob_UpdateParts(((Mob *)areaRoute->mob)->layout, 0, 0, 0);
        if (areaRoute->step == 11)
            AreaRoute_UpdateStub(areaRoute);
        break;
    }
}
