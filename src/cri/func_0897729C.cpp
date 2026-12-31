#include "game/addr.h"

struct S1;
struct S1 { int f0; char pad4[0x50]; int f54; };
extern "C" int memset(S1*, int, Addr);
extern "C" int criCs_Create(void*, int);
extern "C" int func_08977314(S1*);
extern "C" int func_0897A53C(void*);
extern "C" void* func_0897729C(S1* p0){ memset(p0, 0, 92); int r1 = criCs_Create(((char*)p0 + 4), 72); p0->f0 = r1; if (r1 == 0) { func_08977314(p0); return 0; } int r3 = func_0897A53C(((char*)p0 + 76)); p0->f54 = r3; if (r3 == 0) { func_08977314(p0); return 0; } return p0; }
