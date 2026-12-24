#include "game/battle_funcs.h"
#include "game/battle_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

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
