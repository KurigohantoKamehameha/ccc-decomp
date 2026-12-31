#include "game/ref.h"

struct S; int func_089789F0(struct S*, int, long long*); struct S { char p[0x98]; REF(struct S) f98; char q[0x24]; int fC0; };
int func_0897F6F0(struct S* s, long long* out){ int r = -1; if (s->f98 == 0 || s->fC0 == 0) { *out = -1; } else { r = 0; if (func_089789F0(s->f98, s->fC0, out) != 0 || *out < 0) r = -1; } return r; }
