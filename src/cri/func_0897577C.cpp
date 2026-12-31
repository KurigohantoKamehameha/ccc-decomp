#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_0897C4A8(Addr, void*);
extern "C" int func_0897577C(S1* p0){ int l0; func_0897C4A8(p0->f4, (&l0)); return l0; }
