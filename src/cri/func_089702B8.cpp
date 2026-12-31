#include "game/addr.h"

struct S1;
struct S1 { char pad0[0x18]; int f18; };
extern "C" S1* func_08974404(Addr);
extern "C" int func_089702B8(int p0){ S1* r0 = func_08974404(p0); if (r0 == 0) { return ((0 + 0) + 0); } return (r0->f18 + 0); }
