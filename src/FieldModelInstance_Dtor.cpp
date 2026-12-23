#include "game/funcs.h"
extern "C" int func_088FB1C4(int, int);
extern "C" void FieldModelInstance_Dtor(int p0, int p1){ if (p0 == 0) { return; } func_088FB1C4(p0, 0x2); if ((p1 & 0x1) == 0) { return; } Mem_Free((void *)(p0)); return; }
