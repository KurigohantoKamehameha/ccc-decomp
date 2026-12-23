#include "game/save.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; char padC[0x4]; int f10; };
extern "C" void Field_RequestArea(int p0, int p1){ g_GameState.flags = (g_GameState.flags | 0x40000); g_GameState.f8 = p0; g_GameState.f10 = p1; }
