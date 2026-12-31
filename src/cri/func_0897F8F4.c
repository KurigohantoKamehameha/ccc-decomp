#include "game/addr.h"

extern char D_08A2457C[1], D_08A245B8[1]; void func_089848EC(int, const char*); int func_0897D498(int, int, int); struct S { int f0, f4, f8; char p[0x84]; int f90, f94, f98; char q[0x10]; char fAC; char r[0xF]; int fBC, fC0; };
int func_0897F8F4(struct S* s, int a, int b){ if (s->f90 == 1) { func_089848EC(0, D_08A2457C); return -1; } s->f94 = -1; s->fC0 = b; s->f98 = 0; s->fBC = func_0897D498(s->f4, s->f8, a); s->f90 = 0; s->fAC = 0; if (s->fBC == 0) { func_089848EC(0, D_08A245B8); s->f90 = 3; return -1; } return 0; }
