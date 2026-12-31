#include "game/ref.h"

struct N { int x; }; struct L { REF(struct N) f0; }; struct G { char p[0x3C]; REF(struct L) f3C; }; extern REF(struct G) D_08AF0D30; void func_0896F14C(struct N*);
void func_0896F1C8(void){ struct N* p = D_08AF0D30->f3C->f0; if (p) func_0896F14C(p); }
