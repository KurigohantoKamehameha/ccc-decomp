#include "game/funcs.h"
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" void File_FreeBuffer(Hp* h, void* p){ Heap_FreeOrFail(Heap_Get(h->f14), p); }
