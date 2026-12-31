#include "game/addr.h"

extern int D_08AF0D58;
extern int D_08AF0D54;
int criCs_Enter(Addr);
int func_0896F35C(int);
int func_0896F2B0(Addr);
int criCs_Leave(Addr);
int func_08971DA0(void){ criCs_Enter(D_08AF0D58); func_0896F35C((0 + 0)); criCs_Enter(D_08AF0D54); func_0896F2B0((0 + 0)); criCs_Leave(D_08AF0D54); criCs_Leave(D_08AF0D58); return (0 + 0); }
