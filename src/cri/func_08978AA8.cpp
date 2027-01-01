#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x20]; int f20; };
extern "C" int func_08978AA8(S1* p0, int p1){ if (p0->f20 == 0) { return -1; } int r0 = ((int (*)(Addr))AS_POINTER(p0->f20))(p1); return r0; }
