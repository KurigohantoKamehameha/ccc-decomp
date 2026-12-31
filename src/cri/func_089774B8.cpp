#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x54]; int f54; int f58; };
extern "C" int func_0897A558(Addr, Addr);
extern "C" void func_089774B8(S1* p0, int p1, int p2){ if (p2 == 0) { func_0897A558(p0->f54, p1); return; } if (p0->f58 != 0) { func_0897A558(p0->f54, p1); return; } p0->f58 = p1; return; }
