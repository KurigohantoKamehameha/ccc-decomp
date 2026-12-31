#include "game/addr.h"
#include "game/unsized.h"
struct S1;
struct S1 { int f0; };
extern "C" char D_08A24028[UNSIZED];
extern "C" int strlen(Addr);
extern "C" int strncmp(Addr, void*, Addr);
extern "C" int func_0897D930(int p0, S1* p1){ int r0 = strlen(p0); if (((unsigned int)r0 < 13) == 0) { int r1 = strncmp(p0, (&D_08A24028), 9); if (r1 != 0) { p1->f0 = 0; return 0; } p1->f0 = 1; return 0; } p1->f0 = 0; return 0; }
