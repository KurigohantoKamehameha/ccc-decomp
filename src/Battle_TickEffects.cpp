extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
}
extern "C" int g_TickResultFrames;

void Battle_TickEffects(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        bool has = Battle_UnitAt(battle->units, i) != 0;
        if (has)
            BattleUnit_TickEffects(Battle_UnitAt(battle->units, i), 1);
    }
    g_TickResultFrames = 0;
}
