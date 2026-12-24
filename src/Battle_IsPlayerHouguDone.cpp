#include "game/battle.h"

extern "C" {
extern unsigned char g_PlayerHouguStarted;
int BattleUnit_IsActionDone(BattleUnit *);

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
