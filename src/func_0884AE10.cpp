struct S1;
struct S2;
struct S1 { char pad0[0x44]; int f44; int f48; int f4C; int f50; };
struct S2 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" S2 g_GameState;
extern "C" void func_0884AE10(S1* p0){ g_GameState.f34 = p0->f44; g_GameState.f38 = p0->f48; g_GameState.f3C = p0->f4C; g_GameState.f40 = p0->f50; }
