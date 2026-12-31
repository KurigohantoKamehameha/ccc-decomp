#include "game/addr.h"
struct S { char p[0x54]; int f54, f58; }; int func_0897A5A4(Addr);
int func_08977428(struct S* s){ int r = s->f58; if (r) { s->f58 = 0; return r; } return func_0897A5A4(s->f54); }
