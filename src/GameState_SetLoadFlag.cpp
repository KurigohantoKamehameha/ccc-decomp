#include "game/save.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void GameState_SetLoadFlag(void){ g_GameState.flags = (g_GameState.flags | 0x8000000); }
