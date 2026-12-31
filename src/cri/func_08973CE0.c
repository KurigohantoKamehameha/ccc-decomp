#include "game/addr.h"
extern int D_08AF0D60;
int criCs_Enter(Addr);
int func_089853A4(Addr, Addr);
int criCs_Leave(Addr);
int func_08973CE0(int p0, int p1){ criCs_Enter(D_08AF0D60); func_089853A4(((p0 + 0) + 0), ((p1 + 0) + 0)); int r2 = criCs_Leave(D_08AF0D60); return r2; }
