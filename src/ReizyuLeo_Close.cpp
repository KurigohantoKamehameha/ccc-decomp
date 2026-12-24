#include "game/reizyu.h"

extern "C" ReizyuLeo* g_ReizyuLeo;
extern "C" void ReizyuLeo_Close(void){ if (!(g_ReizyuLeo == 0)) { g_ReizyuLeo->done = 0x1; } g_ReizyuLeo = 0; return; }
