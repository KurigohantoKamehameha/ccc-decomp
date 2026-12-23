#include "game/funcs.h"
extern "C" char Palette16x32_Dtor[];
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" void CostumePalettes_Dtor(int p0, int p1){ if (p0 == 0) { return; } __vec_delete(p0, 0x3, 0x40, (&Palette16x32_Dtor), 0, 0); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
