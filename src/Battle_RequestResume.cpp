extern "C" unsigned char g_BattleResumeRequested;
extern "C" int g_BattleSuspended;

extern "C" void Battle_RequestResume(void)
{
    g_BattleResumeRequested = 1;
    g_BattleSuspended = 0;
}
