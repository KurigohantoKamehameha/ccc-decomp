#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x64]; int f64; char pad68[0x70]; int fD8; };
extern "C" int func_089855A4(Addr, int);
extern "C" void func_08977268(S1* p0, int priority){ if (p0->f64 == 1) { func_089855A4(p0->fD8, priority); return; } return; }
