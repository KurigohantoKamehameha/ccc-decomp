#include "game/battle_funcs.h"

extern "C" unsigned char g_BattlePhase2Arg;

void Battle_DrawPhase2(Battle *battle)
{
    if (g_BattlePhase2Arg == 0) {
        return;
    }
    Battle_DrawPhase4(battle);
}
