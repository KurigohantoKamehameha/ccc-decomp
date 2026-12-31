#include "game/addr.h"
struct S { int f0, f4, f8; char p[0x48]; signed char f54; char q[3]; signed char f58; }; void func_089789C0(Addr, int);
int func_0898059C(struct S* s){ if (s->f58 != 0) { func_089789C0(s->f0, s->f4); s->f4 = 0; } if (s->f54 != 0) s->f8 = 7; else s->f8 = 5; return 0; }
