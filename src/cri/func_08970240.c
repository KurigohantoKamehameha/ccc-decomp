#include "game/addr.h"
struct S { char p[0x18]; int f18; char q[0xC]; int f28; }; int func_0897D7B0(Addr, int, Addr, Addr); int func_0896FF04(Addr, int, int, int);
int func_08970240(struct S* s, int b, int c, int d, int e, int g){ if (d != 1 && s != 0 && s->f18 == 2 && s->f28 != 0) return func_0897D7B0(e, g, s->f28, b); return func_0896FF04(c, b, e, g); }
