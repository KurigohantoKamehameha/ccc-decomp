#include "game/funcs.h"
extern "C" void func_088FB21C(void*);
extern "C" void func_088FB1C4(void* r, int flag){ if (r) { func_088FB21C(r); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), r); } }
