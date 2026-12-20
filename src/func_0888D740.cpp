#include "game/funcs.h"
#include "game/protos.h"
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_0888D740(S* s){ Layout_Draw(s->v); }
