#include "game/addr.h"
struct S1;
struct S1 { char pad0[0xB4]; int fB4; int fB8; };
extern "C" void func_0897F584(S1* p0){ if (p0->fB4 != 0) { ((int (*)(Addr, S1*))AS_POINTER(p0->fB4))(p0->fB8, p0); return; } return; }
