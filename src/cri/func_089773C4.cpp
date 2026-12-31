#include "game/ref.h"

struct S { char pad[0x54]; REF(void) v; };
extern "C" void func_0897A568(void*, void*);
extern "C" void func_089773C4(S* s, void* node){ func_0897A568(s->v, node); }
