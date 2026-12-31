#include "game/ref.h"

struct S { int f0; REF(struct S) f4; REF(struct S) f8; }; void func_0896ED08(struct S*);
void func_0896EDEC(struct S* s){ if (s->f8) func_0896EDEC(s->f8); if (s->f4) func_0896EDEC(s->f4); func_0896ED08(s); }
