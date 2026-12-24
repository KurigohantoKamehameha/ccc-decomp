#include "game/battle_funcs.h"

extern "C" unsigned char g_BattleSuspendRequested;
extern "C" int g_BattleSuspended;

void Battle_RequestSuspend(void)
{
    g_BattleSuspendRequested = 1;
    g_BattleSuspended = 1;
}
