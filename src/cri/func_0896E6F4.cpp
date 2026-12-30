#include "game/unsized.h"
struct S1;
struct S1 { int f0; };
extern "C" char D_08AF0D0C[UNSIZED];
extern "C" int func_08984348(void*, int);
extern "C" int func_0897DEA4();
extern "C" int func_0896E6F4(int p0, S1* p1){ int r0 = func_08984348((&D_08AF0D0C), 1); if (r0 == 1) { if (p1 != 0) { p1->f0 = r0; return 0; } return 0; } if (p1 != 0) { p1->f0 = 0; func_0897DEA4(); func_08984348((&D_08AF0D0C), 0); return 0; } func_0897DEA4(); func_08984348((&D_08AF0D0C), 0); return 0; }
