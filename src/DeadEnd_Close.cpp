#include "game/dead_end.h"

struct G2 { int a; unsigned f; };
extern "C" struct DeadEnd *g_DeadEnd;
extern "C" struct G2 g_GameState;
extern "C" void DeadEnd_Close(void){ if (g_DeadEnd) { g_DeadEnd->done = 1; g_DeadEnd = 0; g_GameState.f &= ~0x100000; } }
