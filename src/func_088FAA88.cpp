#include "game/funcs.h"
struct R { void* f0; };
extern "C" void func_088FAAE0(R*);
extern "C" void func_088FAA88(R* r, int flag){ if (r) { func_088FAAE0(r); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), r); } }
