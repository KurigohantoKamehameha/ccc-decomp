#include "game/addr.h"
int func_089861CC(Addr, Addr); void func_08986264(Addr, int, int, int*);
Addr func_08980AC0(int a, int b, int c, int* out){ int st[8]; int i = func_089861CC(a, c); if (i < 0) { *out = -1; return 0; } func_08986264(a, b, i, st); *out = st[3]; return st[2]; }
