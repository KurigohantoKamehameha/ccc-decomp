struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" S1 g_GameState;
extern "C" int memset(S1*, int, int);
extern "C" int GameState_Reset(void){ int r0 = memset((&g_GameState), 0, 0x64); g_GameState.f8 = -1; g_GameState.fC = -1; return r0; }
