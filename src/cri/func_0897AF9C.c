#include "game/addr.h"

extern char D_08A239E0[1], D_08A239EC[1]; void func_08984A78(int, const char*, int); int func_0897B318(Addr, int, Addr, int, int); int func_0897B3D0(int, long long, long long, Addr, long long);
int func_0897AF9C(int h, int a, Addr b, long long x, long long y, Addr z, long long w){ int r; if (h == 0) { func_08984A78(0, D_08A239EC, -2); return -2; } if (x < 0) { func_08984A78(0, D_08A239E0, -2); return -2; } r = func_0897B318(h, a, b, -1, 0); if (r != 0) return r; return func_0897B3D0(h, x, y, z, w); }
