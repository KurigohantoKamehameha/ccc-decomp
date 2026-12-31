#include "game/ref.h"
#include "game/addr.h"

struct T { int f0; }; struct H { char p[0x20]; char f20[0x1D0]; REF(struct T) f1F0; }; struct B { char p[0x1C]; int f1C; char q[0x1C]; REF(struct H) f3C; }; int func_08975230(void*);
struct H* func_08970E3C(struct B* b){ struct H* h = b->f3C; if (h == 0) return 0; if (b->f1C == 2) return func_08975230(h->f20) == 1 ? h : 0; if (b->f1C != 3) return 0; if (h->f1F0 == 0) return 0; return h->f1F0->f0 == 2 ? h : 0; }
