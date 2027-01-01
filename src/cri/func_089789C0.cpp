#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x10]; int f10; };
extern "C" int func_089789C0(S1* p0, int p1){ if (p0->f10 == 0) { return -1; } ((int (*)(Addr))AS_POINTER(p0->f10))(p1); return 0; }
