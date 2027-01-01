#include "game/ref.h"
#include "game/addr.h"

typedef void (*F)(Addr, Addr); extern REF_OF(F) D_08AF0D04; extern char D_08A21578[1]; void func_08973068(int*, int*, int*); void func_08972F80(Addr, Addr); void func_089848EC(int, const char*);
int criFs_EndGroup(void){ struct { int a, b, c; } g; func_08973068(&g.a, &g.b, &g.c); if (g.a == 0) { func_089848EC(0, D_08A21578); return -1; } if (D_08AF0D04 != 0) D_08AF0D04(g.b, g.c); func_08972F80(0, 0); return 0; }
