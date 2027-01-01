#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int func_089870A0(S1* p0, int p1){ return ((int (*)(Addr, Addr))AS_POINTER(p0->f4))(p0->f8, p1); }
