#include "game/battle_funcs.h"
#include "game/battle_globals.h"

void Battle_RequestSuspend(void)
{
    g_BattleSuspendRequested = 1;
    g_BattleSuspended = 1;
}
