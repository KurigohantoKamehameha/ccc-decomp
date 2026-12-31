#include "game/addr.h"

struct P { int x, y; }; int func_08974404(Addr); int func_0897313C(Addr, struct P*, Addr);
int func_08973284(int a, int b, int c){ struct P s; s.x = 0; s.y = b; return func_0897313C(func_08974404(a), &s, c); }
