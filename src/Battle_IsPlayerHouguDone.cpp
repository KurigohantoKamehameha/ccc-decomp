#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/player_globals.h"

extern "C" {

int Battle_IsPlayerHouguDone(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (units[0]->state == 0x1F)
        g_PlayerHouguStarted = 1;
    if (g_PlayerHouguStarted && BattleUnit_IsActionDone(units[0]))
        r = 1;
    return r;
}
}
