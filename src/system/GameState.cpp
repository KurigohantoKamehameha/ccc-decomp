#include "game/addr.h"
#include "game/effect_system_funcs.h"
#include "game/game_state_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/game_flags.h"

void GameState_Set(int pauseMode)
{
    (*(int *)&g_GameState) = pauseMode;
    if (pauseMode != 0) {
        EffectSystem_SetPaused(1);
        return;
    }
    EffectSystem_SetPaused(0);
}

int GameState_NextSerial(void)
{
    int serial = g_GameState.serial++;
    if (!(serial < 10000))
        serial = 0;
    return serial;
}

void GameState_SetAiValue(int aiValue)
{
    g_GameState.aiValue = aiValue;
}

int GameState_GetAiValue(void)
{
    return g_GameState.aiValue;
}

Addr GameState_Reset(void)
{
    Addr result = (Addr)memset(&g_GameState, 0, 0x64);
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
    g_GameState.flags = (g_GameState.flags | GAME_TITLE);
}
