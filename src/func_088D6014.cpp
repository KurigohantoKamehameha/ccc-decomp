#include "game/funcs.h"
extern "C" char func_089A4DF0[];
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" void func_088D6014(int p0, int p1){ if (p0 == 0) { return; } __vec_delete((p0 + 8512), 0xA, 0x70, (&func_089A4DF0), 0, 0); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
