#include "game/save.h"
struct S1;
struct S1 { char pad0[0x50]; int f50; int f54; int f58; };
extern "C" int func_08866618(int, int);
extern "C" int func_0886B900(int p0, int p1, int p2, int p3, int p4){ int r0 = func_08866618(p0, p4); if (r0 == 0) { return r0; } g_GameState.ev[7] = p1; g_GameState.ev[8] = p2; g_GameState.ev[9] = p2; return r0; }
