#include "game/save.h"
struct S1;
struct S1 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_SetBloom(int p0, int p1, int p2, int p3, int p4, int p5){ int r0 = BattleUnit_CheckCond(p0, p5); if (r0 == 0) { return 0; } g_GameState.ev[0] = p1; g_GameState.ev[1] = p2; g_GameState.ev[2] = p3; g_GameState.ev[3] = p4; return 0x1; }
