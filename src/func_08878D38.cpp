#include "game/funcs.h"
extern "C" int func_08878E34(int);
extern "C" void func_08878D38(int p0, int p1){ if (p0 == 0) { return; } func_08878E34(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
