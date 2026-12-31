#include "game/addr.h"
struct S1;
struct S1 { char pad0[0xA8]; int fA8; };
extern "C" int func_0897C6CC(Addr, Addr, Addr);
extern "C" int func_0897C4A8(S1* p0, int p1){ func_0897C6CC(p0->fA8, (0 + 0), (p1 + 0)); return (0 + 0); }
