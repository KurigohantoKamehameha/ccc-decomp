#include "game/save.h"
struct S1;
struct S1 { char pad0[0x60]; int f60; };
extern "C" int func_08805944();
extern "C" int Var_Set(int, int);
extern "C" int func_0880737C(int);
extern "C" void func_0880747C(void){ int r0 = func_08805944(); g_Save.f60 = r0; Var_Set(0x32, 0); Var_Set(0x33, 0); Var_Set(0x34, 0); Var_Set(0x35, 0); if (g_Save.f60 <= 0) { return; } func_0880737C(g_Save.f60); return; }
