#include "game/addr.h"
struct S { char p[0x18]; int cs; }; void criCs_Enter(Addr); void criCs_Leave(Addr); int func_08984E18(struct S*, Addr);
Addr func_08984DC8(struct S* s, int a){ int r; criCs_Enter(s->cs); r = func_08984E18(s, a); criCs_Leave(s->cs); return r; }
