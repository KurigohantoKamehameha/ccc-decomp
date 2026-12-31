#include "game/addr.h"
extern int D_08AF0D60;
int criCs_Enter(Addr);
int func_08985340(Addr, int);
int criCs_Leave(Addr);
int func_08973C84(int p0, int p1){ criCs_Enter(D_08AF0D60); int r1 = func_08985340(((p0 + 0) + 0), ((p1 + 0) + 0)); criCs_Leave(D_08AF0D60); return ((r1 + 0) + 0); }
