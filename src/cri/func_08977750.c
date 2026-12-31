#include "game/ref.h"
#include "game/addr.h"

struct G { int f0, f4, f8, fC; }; extern REF(struct G) D_08AF1440; struct P { int f0; short h4, h6; int f8; int fC; }; struct P* func_08984DC8(Addr, int); int func_0897AA30(int*); void func_08984F9C(Addr, struct P*);
struct P* func_08977750(void){ int id = 0; struct P* p = func_08984DC8(D_08AF1440->fC, 0); if (p == 0) return 0; if (func_0897AA30(&id) != 0) { func_08984F9C(D_08AF1440->fC, p); return 0; } p->f0 = 0; p->h4 = 0; p->h6 = 0; p->f8 = 0; p->fC = id; return p; }
