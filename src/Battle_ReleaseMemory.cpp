#include "game/battle_funcs.h"
#include "game/battle_mem_funcs.h"

extern "C" int g_BattleSuspended;
extern "C" char g_BattleSuspendRequested;
extern "C" char g_BattleResumeRequested;

void Battle_ReleaseMemory(void)
{
    g_BattleSuspended = 0;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    BattleMem_Unlock();
}
