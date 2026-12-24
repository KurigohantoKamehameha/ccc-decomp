#include "game/funcs.h"
extern "C" char s_cheekShape[];
extern "C" int Actor_ShowCheek(int p0, int p1){ int r0 = Model_ShowMesh((p0 + 1008), (&s_cheekShape), ((p1 != 0) & 0xFF)); return r0; }
