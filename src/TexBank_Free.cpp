#include "game/funcs.h"
#include "game/protos.h"
extern "C" void func_088F0664(void*);
extern "C" void TexBank_Free(int x){ void* p = TexBank_Get(x); if (p) func_088F0664(p); }
