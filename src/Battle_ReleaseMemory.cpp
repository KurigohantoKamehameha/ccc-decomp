extern "C" int g_BattleSuspended;
extern "C" char g_BattleSuspendRequested;
extern "C" char g_BattleResumeRequested;
extern "C" void BattleMem_Unlock(void);

extern "C" void Battle_ReleaseMemory(void)
{
    g_BattleSuspended = 0;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    BattleMem_Unlock();
}
