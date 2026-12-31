#include "game/addr.h"
struct S1;
struct S1 { int f0; int f4; int f8; char padC[0x4B]; signed char f57; };
extern "C" int func_08978BC4(Addr, int);
extern "C" int func_08980548(S1* p0){ if (!(p0->f57 != 0)) { p0->f8 = 4; return 1; } func_08978BC4(p0->f0, p0->f4); p0->f8 = 4; return 0; }
