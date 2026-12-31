#include "game/addr.h"
struct G { char p[0x44]; int f44; int f48; char q[0x58]; float fA4; int fA8; int fAC; }; extern int D_08AF28B8; extern struct G D_08AF28BC; extern float D_08A27410; void func_089854E4(Addr); void func_08984448(Addr); void func_08985D60(void);
void func_0898589C(void){ struct G* g = &D_08AF28BC; if (D_08AF28B8 == 1) { if (g->f44) { func_089854E4(g->f44); g->f44 = 0; } if (g->f48 && !g->fAC) { func_08984448(g->f48); g->f48 = 0; } func_08985D60(); g->fA8 = 0; g->fA4 = D_08A27410; } D_08AF28B8--; }
