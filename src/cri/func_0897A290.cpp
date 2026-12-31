#include "game/addr.h"
#include "game/unsized.h"
extern "C" int D_08AF14A0;
extern "C" char D_08AF14A4[UNSIZED];
extern "C" int strlen(Addr);
extern "C" int strncmp(Addr, void*, Addr);
extern "C" int func_0897A290(int p0){ if (D_08AF14A0 != 0) { int r0 = strlen(p0); int r1 = strlen((Addr)(&D_08AF14A4)); if ((r0 < r1) != 0) { return 0; } int r2 = strncmp((p0 + (r0 - r1)), (&D_08AF14A4), r1); return ((unsigned int)r2 < 1); } return 0; }
