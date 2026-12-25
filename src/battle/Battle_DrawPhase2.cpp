#include "game/battle_funcs.h"

extern "C" unsigned char g_BattlePhase2Arg;

void Battle_DrawPhase2(int p0)
{
    if (g_BattlePhase2Arg == 0) {
        return;
    }
    Battle_DrawPhase4(p0, g_BattlePhase2Arg);
}
