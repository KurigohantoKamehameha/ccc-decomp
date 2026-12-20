#include "game/funcs.h"
extern "C" int func_0880F730(int);
extern "C" void func_0880F4B8(int p0, int p1){ if (p0 == 0) { return; } func_0880F730(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
