#include "game/addr.h"
#include "game/ref.h"

typedef int (*F)(Addr, long long, long long, Addr, long long); struct S { char p[40]; REF_OF(F) f; };
int func_08978B14(struct S* s, int a, long long b, long long c, int d, long long e){ if (s->f == 0) return -1; return s->f(a, b, c, d, e); }
