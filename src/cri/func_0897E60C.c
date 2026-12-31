#include "game/addr.h"
extern char D_08A2430C[1]; extern int D_08AF253C; void func_08984A78(int, const char*, int); void func_0897C424(Addr, int); void func_0897AC98(Addr); void func_0897FE1C(Addr, int); void func_0897F3F8(Addr); void func_08984F9C(Addr, void*); struct S { int f0, f4; };
int func_0897E60C(struct S* s){ int bad = s == 0; if (bad) { func_08984A78(0, D_08A2430C, -2); return -2; } if (s->f0 != 0) { func_0897C424(s->f0, 1); func_0897AC98(s->f0); } if (s->f4 != 0) { func_0897FE1C(s->f4, 1); func_0897F3F8(s->f4); } if (D_08AF253C != 0) func_08984F9C(D_08AF253C, s); return 0; }
