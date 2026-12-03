struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; char padC[0x4]; int f10; };
extern "C" S1 g_GameState;
extern "C" void func_089685D0(int p0, int p1){ g_GameState.f4 = (g_GameState.f4 | 0x40000); g_GameState.f8 = p0; g_GameState.f10 = p1; }
