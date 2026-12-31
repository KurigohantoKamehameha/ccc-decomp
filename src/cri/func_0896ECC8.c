#include "game/ref.h"

struct S { REF(struct S) f0; REF(struct S) f4; REF(struct S) f8; };
void func_0896ECC8(struct S* s){ struct S* p = s->f0; if (p != 0) { if (p->f4 == s) { p->f4 = s->f4; } else { p->f8 = s->f4; } } if (s->f4 != 0) { s->f4->f0 = p; } s->f0 = 0; s->f4 = 0; s->f8 = 0; }
