#include "game/battle_unit.h"
#include "game/battle.h"
extern int func_08841D30(BattleUnit *unit);
extern int func_088423E0(BattleUnit *unit);

int func_0884CAE4(Battle *battle)
{
    int result = 0;
    int mode = 6;
    unsigned int flags = battle->fF0;
    battle->fDC = mode;

    if (flags & 1) {
        int total = 0;
        unsigned int ready = 0;
        int i = 0;
        BattleUnit **slot = battle->units;

        do {
            BattleUnit *unit = i < 0 || i >= 4 ? 0 : *slot;
            if (func_08841D30(unit)) {
                ++total;
                unit = i < 0 || i >= 4 ? 0 : *slot;
                if (unit->state == mode && func_088423E0(i < 0 || i >= 4 ? 0 : *slot)) {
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
