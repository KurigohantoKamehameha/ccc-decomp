#include "game/funcs.h"
struct S { char pad[0x14B7]; char v[4]; };
extern "C" void func_08805F44(S* s){ Flag_Get((int)(s->v)); }
