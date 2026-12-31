#include "game/addr.h"

struct S1;
struct S1 { char pad0[0x5C]; int f5C; char pad60[0x4]; int f64; char pad68[0x24]; int f8C; };
extern "C" int func_0897737C(Addr, void*);
extern "C" int func_0897724C(int);
extern "C" void func_089770F4(S1* p0, Addr p1){ func_0897737C(p0->f5C, ((char*)p1 + 8)); if (p0->f64 == 1) { func_0897724C(p0->f8C); return; } return; }
