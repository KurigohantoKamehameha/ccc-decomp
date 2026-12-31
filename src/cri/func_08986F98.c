#include "game/addr.h"
struct E { int a, h; }; struct S { int f0; char p[0x30]; int f34; struct E e[4]; int f58; int f5C; }; void func_089870A0(Addr, int); void func_08987B04(struct S*, int);
void func_08986F98(struct S* s){ int h = s->f0; int i; if ((s->f34 != 0) & (h != 0)) func_089870A0(h, s->f5C); for (i = 0; i < 4; i++) { if (s->e[i].h) func_08987B04(s, i); } func_089870A0(h, s->f58); }
