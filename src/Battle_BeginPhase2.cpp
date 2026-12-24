#include "game/battle.h"
#include "game/battle_funcs.h"

extern "C" {
extern signed char g_BattlePhase2Arg;

int Battle_BeginPhase2(Battle *battle, int arg1)
{
    unsigned long new_var;
    int new_var2;
    new_var = 0;
    new_var2 = arg1 & 0xFF;
    battle->phase = 2;
    g_BattlePhase2Arg = new_var2;
    return new_var;
}
}
