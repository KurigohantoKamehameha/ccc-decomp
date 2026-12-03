struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" S1 g_GameState;
extern "C" void func_08805B58(int p0){ g_GameState.f28 = p0; }
