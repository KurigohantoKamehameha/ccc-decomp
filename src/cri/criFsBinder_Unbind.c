#include "game/addr.h"

struct B { char p[0x18]; int f18; }; extern int D_08AF0D5C, D_08AF0D50; extern char D_08A21ED0[1], D_08A21F14[1]; struct B* func_08974404(Addr); void criCs_Enter(Addr); void criCs_Leave(Addr); int func_08971C18(struct B*, Addr); void func_089848EC(int, const char*);
int criFsBinder_Unbind(Addr id){ struct B* b; int n; b = func_08974404(id); if (b == 0) { func_089848EC(1, D_08A21ED0); return -2; } if (b->f18 == 2) { func_089848EC(0, D_08A21F14); return -1; } criCs_Enter(D_08AF0D5C); n = func_08971C18(b, id); D_08AF0D50 = D_08AF0D50 - n; criCs_Leave(D_08AF0D5C); return 0; }
