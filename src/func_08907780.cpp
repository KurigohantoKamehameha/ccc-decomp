#include "game/funcs.h"
extern "C" void func_089077D8(void*);
extern "C" void func_08907780(void* r, int flag){ if (r) { func_089077D8(r); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), r); } }
