#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_0897C300(Addr, void*);
extern "C" int func_08974710(S1* p0){ int l0; if (p0->f4 == 0) { return 3; } func_0897C300(p0->f4, (&l0)); return l0; }
