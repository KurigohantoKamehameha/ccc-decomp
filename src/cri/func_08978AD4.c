#include "game/ref.h"

typedef int (*F)(int, long long*); struct S { char p[36]; REF_OF(F) f; };
int func_08978AD4(struct S* s, int a, long long* o){ *o = -1; if (s->f == 0) return -1; return s->f(a, o); }
