#include "game/unit_events.h"

extern "C" void BattleUnit_StartShot(BattleUnit *, int, int, int, int);

extern "C" int BattleUnit_RunShotEvents(BattleUnit *unit)
{
    if (unit && unit->cameraEvents.size()) {
        List<UnitCameraEvent>::iterator it;
        it = unit->cameraEvents.begin();
        while (it != unit->cameraEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitCameraEvent e = *it;
                BattleUnit_StartShot(unit, e.a, e.b, e.c, e.cond);
                it = unit->cameraEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
