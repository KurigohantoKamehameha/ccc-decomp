#include "game/addr.h"
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_08974710(S1*);
extern "C" int func_0897AC98(Addr);
extern "C" void func_089746C0(S1* p0){ if (p0->f0 == 19) { int r0 = func_08974710(p0); if (r0 != 2) { return; } func_0897AC98(p0->f4); p0->f4 = 0; return; } return; }
