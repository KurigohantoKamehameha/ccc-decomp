#include "game/save.h"
GameState;
extern "C" int memset(GameState *, int, int);

extern "C" int GameState_Reset(void)
{
    int result = memset((&g_GameState), 0, 0x64);
    g_GameState.nextArea = -1;
    g_GameState.fC = -1;
    return result;
}
