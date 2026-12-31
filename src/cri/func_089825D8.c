#include "game/addr.h"

struct S { int f0; int f4; int f8; int fC; }; void func_08986F98(Addr);
void func_089825D8(struct S* s){ if (s->fC) { func_08986F98(s->fC); s->fC = 0; } if (s->f8) { func_08986F98(s->f8); s->f8 = 0; } if (s->f4) { func_08986F98(s->f4); s->f4 = 0; } }
