#include "game/addr.h"
struct S { char p[0x88]; int f88; char q[4]; int f90; char r[0x18]; char fAC; }; void func_08980050(Addr);
int func_0897FD40(struct S* s){ if (s->f90 == 1) { func_08980050(s->f88); s->fAC = 1; } else s->f90 = 0; return 0; }
