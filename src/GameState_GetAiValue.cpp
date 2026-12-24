#include "game/save.h"
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int GameState_GetAiValue(void){  return g_GameState.f28; }
