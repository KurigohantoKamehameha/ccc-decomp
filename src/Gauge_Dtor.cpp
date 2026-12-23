#include "game/funcs.h"
extern "C" int Gauge_Release(int);
extern "C" void Gauge_Dtor(int p0, int p1){ if (p0 == 0) { return; } Gauge_Release(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
