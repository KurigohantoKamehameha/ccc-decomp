#include "game/layout.h"

struct S1;
struct S1 { char pad0[0xCC]; int fCC; char padD0[0x4]; unsigned char fD4; };
extern "C" int Layout_TryPlayMotion(void *, int, int, int);
extern "C" int Layout_PlayMotion(void *, int, int, int);
extern "C" int EventUI_PlayMotion(S1* p0){ if (!(p0->fD4 != 0)) { int r1 = Layout_PlayMotion(((char*)p0 + 80), p0->fCC, 0x1, 0); return r1; } int r0 = Layout_TryPlayMotion(((char*)p0 + 80), p0->fCC, 0x1, 0); return r0; }
