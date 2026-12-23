#include "game/funcs.h"
extern "C" int TexBank_Destroy(int);
extern "C" void func_0881F174(int p0){ if (p0 == 0) { return; } TexBank_Destroy((p0 + 4)); Mem_Free((void *)(p0)); return; }
