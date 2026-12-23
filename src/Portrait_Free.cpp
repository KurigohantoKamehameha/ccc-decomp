#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* Portrait_Find();
extern "C" void Portrait_Free(void){ S1* r0 = Portrait_Find(); if (r0 == 0) { return; } TexBank_Free(r0->f4); return; }
