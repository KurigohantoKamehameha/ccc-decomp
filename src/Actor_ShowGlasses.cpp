#include "game/funcs.h"
extern "C" char s_glassShape[];
extern "C" int Actor_ShowGlasses(int p0, int p1){ int r0 = Model_ShowMesh((p0 + 1008), (&s_glassShape), ((p1 != 0) & 0xFF)); return r0; }
