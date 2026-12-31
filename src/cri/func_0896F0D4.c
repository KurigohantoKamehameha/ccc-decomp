#include "game/ref.h"
#include "game/addr.h"

struct S { int f0; REF(struct S) f4; REF(struct S) f8; }; void func_0896F03C(struct S*, Addr);
void func_0896F0D4(struct S* s, Addr a){ if (s == 0) return; if (s->f8) func_0896F0D4(s->f8, a); if (s->f4) func_0896F0D4(s->f4, a); func_0896F03C(s, a); }
