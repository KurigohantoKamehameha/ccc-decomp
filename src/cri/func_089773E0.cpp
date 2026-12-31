#include "game/addr.h"
struct S1;
struct S1 { int f0; };
extern "C" int criCs_Enter(Addr);
extern "C" int func_08977428(S1*);
extern "C" int criCs_Leave(Addr);
extern "C" Addr func_089773E0(S1* p0){ criCs_Enter(p0->f0); int r1 = func_08977428(p0); criCs_Leave(p0->f0); return r1; }
