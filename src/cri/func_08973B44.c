#include "game/addr.h"

extern char D_08A222D8[1]; void func_08984A78(int, const char*, int); int func_08974404(Addr); int func_08970E3C(Addr);
int func_08973B44(Addr id, int* out){ int b; if (out) *out = 0; b = func_08974404(id); if (b == 0 || out == 0) { func_08984A78(0, D_08A222D8, -2); return -2; } if (func_08970E3C(b)) *out = 1; return 0; }
