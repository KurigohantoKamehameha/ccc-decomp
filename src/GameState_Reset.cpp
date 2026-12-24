#include "game/save.h"
#include "game/game_state_funcs.h"
#include "game/libc_funcs.h"
GameState;

int GameState_Reset(void)
{
    int result = (int)memset((&g_GameState), 0, 0x64);
    g_GameState.nextArea = -1;
    g_GameState.fC = -1;
    return result;
}
