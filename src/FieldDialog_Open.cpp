#include "game/save.h"
struct S1;
struct S2;
struct S1 { char pad0[0x168]; int f168; int f16C; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int func_08874024(void*, int);
extern "C" int func_0887402C(void*, int);
extern "C" int func_08873E34(void*, int, int);
extern "C" int FieldDialog_Open(S1* p0, int p1, int p2, int p3){ func_08874024(((char*)p0 + 80), p2); func_0887402C(((char*)p0 + 80), p3); int r2 = func_08873E34(((char*)p0 + 80), p1, 0); p0->f168 = -1; p0->f16C = -1; g_GameState.flags = (g_GameState.flags | 0x100000); return r2; }
