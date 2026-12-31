#include "game/addr.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_0897AA30(void*);
extern "C" int func_0897C424(Addr, int);
extern "C" int func_089744A8(S1* p0){ if (p0->f4 != 0) { return -1; } int r0 = func_0897AA30(((char*)p0 + 4)); if (r0 != 0) { return -1; } func_0897C424(p0->f4, 0); return 0; }
