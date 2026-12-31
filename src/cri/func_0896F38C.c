#include "game/ref.h"

struct S { int f0; REF(struct S) f4; REF(struct S) f8; }; typedef int (*F)(struct S*);
int func_0896F38C(struct S* s, F f){ int n = 0; while (s) { if (s->f8) func_0896F38C(s->f8, f); n += f(s); s = s->f4; } return n; }
