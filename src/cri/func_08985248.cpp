#include "game/addr.h"
#include "game/unsized.h"
extern "C" char D_08A25540[UNSIZED];
extern "C" int memcmp(Addr, void*, Addr);
extern "C" int func_08985248(int p0, int p1){ if (((p1 + 0) < 8) == 0) { int r0 = memcmp(p0, (&D_08A25540), 8); return (((unsigned int)r0 < 1) + 0); } return ((0 + 0) + 0); }
