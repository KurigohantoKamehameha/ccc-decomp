struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" S1 g_GameState;
extern "C" int func_0896ACBC(int);
extern "C" int Flag_Get(int);
extern "C" int func_088061D4(int p0){ int r0 = func_0896ACBC(g_GameState.f1C); int r1 = Flag_Get((((r0 + r0) + p0) + 4421)); return r1; }
