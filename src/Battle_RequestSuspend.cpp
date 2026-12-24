extern "C" unsigned char g_BattleSuspendRequested;
extern "C" int g_BattleSuspended;

extern "C" void Battle_RequestSuspend(void)
{
    g_BattleSuspendRequested = 1;
    g_BattleSuspended = 1;
}
