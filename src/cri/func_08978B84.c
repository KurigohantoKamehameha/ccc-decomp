#include "game/addr.h"
#include "game/ref.h"

typedef int (*F)(Addr, long long*); struct S { char p[0x34]; REF_OF(F) f34; };
int func_08978B84(struct S* s, int a, long long* out){ *out = -1; if (s->f34 == 0) return -1; return s->f34(a, out); }
