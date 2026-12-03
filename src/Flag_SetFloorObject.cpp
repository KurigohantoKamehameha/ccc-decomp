struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" S1 g_GameState;
extern "C" int func_0896ACBC(int);
extern "C" int Flag_Set(int, int);
extern "C" int Flag_SetFloorObject(int p0, int p1){ int r0 = func_0896ACBC(g_GameState.f1C); int r1 = Flag_Set((((r0 + r0) + p0) + 4421), p1); return r1; }
