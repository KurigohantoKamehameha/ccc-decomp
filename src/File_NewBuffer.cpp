#include "game/funcs.h"
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_089BE770[];
extern "C" void* File_NewBuffer(Hp* h, unsigned int size){ return Heap_NewOrFail(Heap_Get(h->f14), size, 3, h->f10, D_089BE770, 0x120); }
