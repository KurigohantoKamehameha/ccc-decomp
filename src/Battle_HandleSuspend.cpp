#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_BattleSuspendRequested, g_BattleResumeRequested;
extern int g_BattleSuspended;

void Battle_HandleSuspend(void)
{
    unsigned char a = g_BattleSuspendRequested, b = g_BattleResumeRequested;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (b)
            Battle_OnResume((Battle *)battle);
        else if (a || g_BattleSuspended)
            Battle_OnSuspend((Battle *)battle);
    }
}
#ifdef __cplusplus
}
#endif
