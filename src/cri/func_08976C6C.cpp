#include "game/addr.h"
#include "game/unsized.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" char D_08A22B30[UNSIZED];
extern "C" char D_08A22B3C[UNSIZED];
extern "C" int func_08984A78(int, void*, int);
extern "C" int strlen(Addr);
extern "C" int func_08984910(int, void*, int);
extern "C" int func_08976C6C(S1* p0){ if (p0 == 0) { func_08984A78(0, (&D_08A22B30), -2); return -1; } int r1 = strlen(p0->f4); if (((unsigned int)r1 < 32) == 0) { func_08984910(0, (&D_08A22B3C), 31); return -1; } return 420; }
