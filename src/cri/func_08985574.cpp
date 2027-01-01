#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x10]; int f10; int f14; };
extern "C" void func_08985574(S1* p0){ if (p0->f10 != 0) { ((int (*)(Addr))AS_POINTER(p0->f10))(p0->f14); return; } return; }
