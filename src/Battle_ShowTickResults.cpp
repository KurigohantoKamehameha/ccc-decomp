#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" int g_TickResultFrames;

int Battle_ShowTickResults(Battle *battle)
{
    if (g_TickResultFrames == 0) {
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

    if (g_TickResultFrames >= 30) {
        return 1;
    }
    ++g_TickResultFrames;
    return 0;
}
