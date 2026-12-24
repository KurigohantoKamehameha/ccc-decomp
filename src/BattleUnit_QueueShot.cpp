#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueShot(BattleUnit *unit, int a, int b, int c, int d, int e)
{
    if (a < 0 || c < 0)
        return;
    UnitCameraEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    it.cond = e;
    unit->cameraEvents.push_back(it);
}
