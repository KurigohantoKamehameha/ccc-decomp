#include "game/battle_unit.h"
#include "game/battle.h"

extern "C" {
extern int BattleUnit_IsDead(BattleUnit *unit);
extern int BattleUnit_IsActionDone(BattleUnit *unit);

int Battle_UpdateDownPhase(Battle *battle)
{
    int result = 0;
    int mode = 6;
    unsigned int flags = battle->resultFlags;
    battle->phase = mode;

    if (flags & 1) {
        int total = 0;
        unsigned int ready = 0;
        int i = 0;
        BattleUnit **slot = battle->units;

        do {
            BattleUnit *unit = i < 0 || i >= 4 ? 0 : *slot;
            if (BattleUnit_IsDead(unit)) {
                ++total;
                unit = i < 0 || i >= 4 ? 0 : *slot;
                if (unit->state == mode && BattleUnit_IsActionDone(i < 0 || i >= 4 ? 0 : *slot)) {
                    ++ready;
                }
            }
            ++i;
            ++slot;
        } while (i < 2);

        if (total == ready) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}
}
