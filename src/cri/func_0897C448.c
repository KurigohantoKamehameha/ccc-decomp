#include "game/addr.h"
extern char D_08A23E34[1]; void func_08984A78(int, const char*, int); int func_0897C704(Addr);
struct T { char p[0xA8]; int fA8; };
int func_0897C448(struct T* t, int* out){ if (t != 0) { if (out != 0) *out = func_0897C704(t->fA8); return 0; } func_08984A78(0, D_08A23E34, -2); return -2; }
