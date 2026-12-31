#include "game/ref.h"

struct S { char pad[0x4]; REF(void) v; };
extern "C" void func_0898528C(void*);
extern "C" void func_08976C50(S* s){ func_0898528C(s->v); }
