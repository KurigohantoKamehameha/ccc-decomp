#include "game/funcs.h"
extern "C" void Layout_Delete(int p0, int p1){ if (p0 == 0) { return; } Layout_Release((void *)(p0)); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
