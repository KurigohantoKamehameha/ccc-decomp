#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x44]; int f44; };
extern "C" int func_08977070(Addr);
extern "C" void func_0897E1B8(S1* p0){ if (!(p0 == 0)) { func_08977070(p0->f44); } return; }
