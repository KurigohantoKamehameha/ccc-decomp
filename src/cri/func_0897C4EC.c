#include "game/addr.h"
extern char D_08A23E4C[1]; void func_08984A78(int, const char*, int); void func_0897C714(Addr, int);
struct T { char p[0x18]; int f18; char q[0xA8-0x1C]; int fA8; char r[0xC0-0xAC]; int fC0; };
int func_0897C4EC(struct T* t, int v){ { int bad_ = t == 0; if (bad_) { func_08984A78(0, D_08A23E4C, -2); return -2; } } t->fC0 = v; t->f18 = v; func_0897C714(t->fA8, v); return 0; }
