#include "game/addr.h"
struct S { int f0, f4, f8, fC; }; void func_08984CA0(Addr);
void func_08978304(struct S* s){ if (s->fC != 0) { func_08984CA0(s->fC); s->fC = 0; s->f4 = 0; } if (s->f8 != 0) { func_08984CA0(s->f8); s->f8 = 0; s->f0 = 0; } }
