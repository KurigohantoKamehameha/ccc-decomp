#include "game/addr.h"
#include "game/unsized.h"
extern "C" char D_08A2163C[UNSIZED];
extern "C" int strncmp(Addr, void*, Addr);
extern "C" int func_0896EB0C(int p0, int p1){ if (((p1 + 0) < 28) == 0) { int r0 = strncmp(p0, (&D_08A2163C), 9); return (((unsigned int)r0 < 1) + 0); } return ((0 + 0) + 0); }
