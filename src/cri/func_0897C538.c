#include "game/addr.h"
extern char D_08A23E58[1], D_08A23E64[1]; void func_08984A78(int, const char*, int); void func_0897C70C(Addr, int); struct S { char p[0xA8]; int fA8; };
int func_0897C538(struct S* s, long long t){ { int bad_ = s == 0; if (bad_) { func_08984A78(0, D_08A23E58, -2); return -2; } } if (t <= 0) { func_08984A78(0, D_08A23E64, -2); return -2; } if (t > 0x7FFFFFFF) t = 0x7FFFFFFF; func_0897C70C(s->fA8, (int)t); return 0; }
