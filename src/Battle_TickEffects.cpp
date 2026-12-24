extern "C" {
#include "game/battle.h"
}
extern "C" int g_TickResultFrames;
extern "C" void BattleUnit_TickEffects(BattleUnit *, int);

extern "C" void Battle_TickEffects(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        bool has = Battle_UnitAt(battle->units, i) != 0;
        if (has)
            BattleUnit_TickEffects(Battle_UnitAt(battle->units, i), 1);
    }
    g_TickResultFrames = 0;
}
