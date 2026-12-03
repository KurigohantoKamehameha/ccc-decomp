struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" S1 g_GameState;
extern "C" int func_0896B21C(void){ if ((g_GameState.f1C < 32) != 0) { return 0; } if ((g_GameState.f1C < 34) == 0) { return 0; } return 0x1; }
