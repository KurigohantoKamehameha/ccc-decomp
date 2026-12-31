#include "game/addr.h"

extern int D_08AF0D54, D_08AF0D58; void criCs_Enter(Addr); void criCs_Leave(Addr); int func_0896F894(void); int func_08971B90(void*, Addr); void func_0896F1C8(void); void func_0896F1FC(void*); void func_0896F2B0(Addr); void func_0896F35C(int);
int func_08971C18(void* b, Addr id){ int n0, n; criCs_Enter(D_08AF0D58); criCs_Enter(D_08AF0D54); n0 = func_0896F894(); if (func_08971B90(b, id) != 0) { criCs_Leave(D_08AF0D54); func_0896F1C8(); criCs_Enter(D_08AF0D54); func_0896F1FC(b); func_0896F2B0(id); func_0896F35C(0); } n = func_0896F894() - n0; criCs_Leave(D_08AF0D54); criCs_Leave(D_08AF0D58); return n; }
