#include "game/save.h"
struct S2;
struct S1;
struct S2 { unsigned char f0; };
struct S1 { char pad0[0x4]; int f4; };
extern "C" void func_088B9834(S2* p0){ p0->f0 = ((g_GameState.flags & 0x100000) != 0); g_GameState.flags = (g_GameState.flags | 0x100000); }
