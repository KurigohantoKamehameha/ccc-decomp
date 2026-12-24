#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_BattleSuspendRequested, g_BattleResumeRequested;
extern int g_BattleSuspended;
extern void *Battle_Get(void);
extern void Battle_OnResume(void *);
extern void Battle_OnSuspend(void *);

void Battle_HandleSuspend(void)
{
    unsigned char a = g_BattleSuspendRequested, b = g_BattleResumeRequested;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (b)
            Battle_OnResume(battle);
        else if (a || g_BattleSuspended)
            Battle_OnSuspend(battle);
    }
}
#ifdef __cplusplus
}
#endif
