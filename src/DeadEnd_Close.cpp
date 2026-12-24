struct M { char pad[0x34]; unsigned char b; };
struct G2 { int a; unsigned f; };
extern "C" struct M *g_DeadEnd;
extern "C" struct G2 g_GameState;
extern "C" void DeadEnd_Close(void){ if (g_DeadEnd) { g_DeadEnd->b = 1; g_DeadEnd = 0; g_GameState.f &= ~0x100000; } }
