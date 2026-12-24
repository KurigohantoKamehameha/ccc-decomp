#include "game/battle.h"

extern "C" int D_08A28464;
extern "C" void BattleUnit_ShowTickResult(BattleUnit *);

extern "C" int Battle_ShowTickResults(Battle *battle)
{
    if (D_08A28464 == 0) {
        int index = 0;
        int inRange = 1;
        BattleUnit **slots = battle->units;
        do {
            if (index < 0 || !inRange ? 0 : *slots) {
                BattleUnit_ShowTickResult(index < 0 || !inRange ? 0 : *slots);
            }
            ++index;
            ++slots;
            inRange = index < 4;
        } while (inRange);
    }

    if (D_08A28464 >= 30) {
        return 1;
    }
    ++D_08A28464;
    return 0;
}
