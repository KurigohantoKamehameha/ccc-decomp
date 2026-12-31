#include "game/addr.h"

struct S1;
struct S1 { char pad0[0x38]; int f38; char pad3C[0x10]; int f4C; };
extern "C" int D_08A2B7E8;
extern "C" int memset(S1*, int, Addr);
extern "C" void* func_0897C614(S1* p0){ memset(p0, 0, 128); p0->f38 = 0; p0->f4C = D_08A2B7E8; return p0; }
