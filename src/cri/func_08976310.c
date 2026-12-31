#include "game/addr.h"
struct S { char p[0x1A8]; int f1A8; int f1AC; int f1B0; int f1B4; long long f1B8; }; int func_08983CD4(struct S*); int func_0897AA30(int*); void func_0897C424(Addr, int);
void func_08976310(struct S* s, int a, int b, long long c){ if (func_08983CD4(s) != 1) { s->f1A8 = 0; s->f1AC = 0; s->f1B0 = 0; s->f1B8 = 0; return; } if (func_0897AA30(&s->f1A8) != 0) { s->f1A8 = 0; return; } func_0897C424(s->f1A8, 0); s->f1AC = b; s->f1B0 = a; s->f1B8 = c; }
