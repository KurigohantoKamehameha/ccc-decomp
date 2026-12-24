#include "game/battle_unit.h"
#include "game/actor.h"

extern "C" {
int BattleMotion_IsLoop(int);
int BattleUnit_PlayMotion(BattleUnit *, int, int);
int Model_IsMotionDone(ActorModel *);
}

extern "C" void BattleUnit_UpdateIdleMotion(BattleUnit *unit)
{
    int current = unit->motionId;
    int motion = current;
    if (BattleMotion_IsLoop(motion) == 0 && Model_IsMotionDone(&((Actor *)unit->actor)->resource) != 0) {
        switch (unit->state) {
        case 6:
            motion = 0x3F0;
            break;
        case 34:
            motion = 0x5E7;
            break;
        }
    }
    if (current != motion) {
        BattleUnit_PlayMotion(unit, motion, 0);
    }
}
