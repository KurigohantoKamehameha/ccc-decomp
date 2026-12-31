#include "game/ref.h"
#include "game/addr.h"

struct T { char p[0x1C]; int f1C; }; struct S { char p[0x14]; int f14; char q[8]; int f20; char r[0x1E0-0x24]; int f1E0; char t[0xC]; REF(struct T) f1F0; }; int func_08975F3C(int*); void func_08978794(int, int*, int*); int func_089789F0(Addr, int, long long*);
int func_089711C8(struct S* s){ struct T* t = s->f1F0; int v = s->f14; if (v == 0) { int ab[2]; long long c; int x; ab[1] = 0; x = func_08975F3C(&s->f20); func_08978794(s->f1E0, &ab[0], &ab[1]); if (ab[1] == 0 || x == 0) return 0; func_089789F0(ab[1], x, &c); v = (int)c; } return v == t->f1C; }
