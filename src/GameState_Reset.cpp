#include "game/save.h"
GameState;
extern "C" int memset(GameState*, int, int);
extern "C" int GameState_Reset(void){ int r0 = memset((&g_GameState), 0, 0x64); g_GameState.f8 = -1; g_GameState.fC = -1; return r0; }
