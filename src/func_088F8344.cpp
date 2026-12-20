#include "game/funcs.h"
#include "game/protos.h"
struct O { int a, b; void* f8; };
extern "C" void func_088F8344(O* o){ if (o) { if (o->f8) Mem_FreeHeap3(o->f8); Mem_Free(o); } }
