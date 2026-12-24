#include "game/save.h"
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" void GameState_SetAiValue(int p0){ g_GameState.f28 = p0; }
