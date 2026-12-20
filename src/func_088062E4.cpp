#include "game/save.h"
struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" int func_0896B02C(int);
extern "C" int Flag_Get(int);
extern "C" int func_088062E4(void){ int r0 = func_0896B02C(g_GameState.area); int r1 = Flag_Get(r0); return r1; }
