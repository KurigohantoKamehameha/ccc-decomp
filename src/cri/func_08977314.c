#include "game/addr.h"

struct S { int f0; char p[0x50]; int f54; char q[4]; }; void func_08984744(Addr); void func_0897A54C(Addr); void memset(void*, int, Addr);
void func_08977314(struct S* s){ if (s->f54) { func_0897A54C(s->f54); s->f54 = 0; } if (s->f0) { func_08984744(s->f0); s->f0 = 0; } memset(s, 0, 0x5C); }
