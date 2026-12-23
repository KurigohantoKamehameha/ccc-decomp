#include "game/funcs.h"
struct S1;
struct S1 { int f0; int f4; };
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" void MotionKeys_Dtor(S1* p0, int p1){ if (!(p0 == 0)) { if (!(p0->f0 == 0)) { __vec_delete(p0->f0, -1, 0x50, 0, 0x1, 0); p0->f0 = 0; } p0->f4 = 0; if (!((p1 & 0x1) == 0)) { Mem_Free(p0); } } return; }
