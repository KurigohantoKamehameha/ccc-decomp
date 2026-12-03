struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1 g_GameState;
extern "C" void func_08807464(void){ g_GameState.f4 = (g_GameState.f4 | 0x200); }
