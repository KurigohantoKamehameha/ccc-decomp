#include "game/layout.h"

struct S1;
struct S1 { char pad0[0xAD4]; int fAD4; int fAD8; };
extern "C" int D_08A29338;
extern "C" int func_08858D4C();
extern "C" int Layout_SetFlags(void *, int);
extern "C" int func_08857E60(S1* p0){ p0->fAD8 = 0; p0->fAD4 = 0; func_08858D4C(); int r1 = Layout_SetFlags(((char*)p0 + 1152), D_08A29338); return r1; }
