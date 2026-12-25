#include "game/effect_system_funcs.h"
#include "game/game_state_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"

void GameState_Set(int arg0)
{
    (*(int *)&g_GameState) = arg0;
    if (arg0 != 0) {
        EffectSystem_SetPaused(1);
        return;
    }
    EffectSystem_SetPaused(0);
}

int GameState_NextSerial(void)
{
    int v = g_GameState.serial++;
    if (!(v < 10000))
        v = 0;
    return v;
}

void GameState_SetAiValue(int p0)
{
    g_GameState.aiValue = p0;
}

int GameState_GetAiValue(void)
{
    return g_GameState.aiValue;
}

int GameState_Reset(void)
{
    int result = (int)memset((&g_GameState), 0, 0x64);
    g_GameState.nextArea = -1;
    g_GameState.fC = -1;
    return result;
}

void GameState_SetLoadFlag(void)
{
    g_GameState.flags = (g_GameState.flags | 0x8000000);
}

void GameState_SetTitleFlag(void)
{
    g_GameState.flags = (g_GameState.flags | 0x200);
}
