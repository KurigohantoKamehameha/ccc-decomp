#include "game/addr.h"
#include "game/ref.h"

typedef int (*F)(Addr, long long*); struct S { char p[0x14]; REF_OF(F) f; };
int func_089789F0(struct S* s, int a, long long* o){ F f; *o = -1; f = s->f; if (f == 0) return -1; return f(a, o); }
