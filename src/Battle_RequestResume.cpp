#include "game/battle_funcs.h"

extern "C" unsigned char g_BattleResumeRequested;
extern "C" int g_BattleSuspended;

void Battle_RequestResume(void)
{
    g_BattleResumeRequested = 1;
    g_BattleSuspended = 0;
}
