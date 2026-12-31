#include "game/addr.h"
#include "game/unsized.h"
extern "C" char D_08A24564[UNSIZED];
extern "C" int func_08984348(void*, int);
extern "C" int func_08984A78(int, void*, int);
extern "C" int func_0897F8F4(Addr, int, int);
extern "C" int func_0897F768(Addr p0, int p1){ int r0 = func_08984348(((char*)p0 + 160), 1); if (r0 == 1) { func_08984A78(0, (&D_08A24564), -4); return -4; } int r2 = func_0897F8F4(p0, p1, 0); func_08984348(((char*)p0 + 160), 0); return r2; }
