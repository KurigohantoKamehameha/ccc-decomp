#include "game/addr.h"

struct S1;
struct S1 { char pad0[0x18]; int f18; char pad1C[0x20]; int f3C; };
extern "C" S1* func_08974404(Addr);
extern "C" int func_0898363C(void*);
extern "C" int func_08973E54(int p0){ S1* r0 = func_08974404(p0); if (r0 == 0) { return 0; } if (r0->f18 == 4) { int r1 = func_0898363C(((char*)AS_POINTER(r0->f3C) + 72)); return r1; } return 0; }
