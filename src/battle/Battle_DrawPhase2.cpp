#include "game/battle_funcs.h"

#include "game/battle_globals.h"

void Battle_DrawPhase2(Battle *battle)
{
    if (g_BattlePhase2Arg == 0) {
        return;
    }
    Battle_DrawPhase4(battle);
}
