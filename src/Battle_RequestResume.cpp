#include "game/battle_funcs.h"
#include "game/battle_globals.h"

void Battle_RequestResume(void)
{
    g_BattleResumeRequested = 1;
    g_BattleSuspended = 0;
}
