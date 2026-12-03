struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" S1 g_GameState;
extern "C" int func_08805B68(void){  return g_GameState.f28; }
