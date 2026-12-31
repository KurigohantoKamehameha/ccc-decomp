#include "game/ref.h"

extern char D_08A24134[1], D_08A24140[1]; void func_08984A78(int, const char*, int); struct D { char p[0x44]; int f44; }; extern REF(struct D) D_08AF1510[1];
int func_0897DE38(unsigned id){ struct D* d; if (id >= 8) { func_08984A78(0, D_08A24134, -2); return 0; } d = D_08AF1510[id]; if (d == 0) { func_08984A78(0, D_08A24140, -6); return 0; } return d->f44; }
