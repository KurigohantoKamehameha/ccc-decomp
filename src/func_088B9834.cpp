struct S2;
struct S1;
struct S2 { unsigned char f0; };
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1 g_GameState;
extern "C" void func_088B9834(S2* p0){ p0->f0 = ((g_GameState.f4 & 0x100000) != 0); g_GameState.f4 = (g_GameState.f4 | 0x100000); }
