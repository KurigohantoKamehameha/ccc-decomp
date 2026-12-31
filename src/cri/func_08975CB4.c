#include "game/addr.h"
struct S { int f0; char p[0x24]; int f28; char q[0x9C]; int fC8; }; long long func_089834A8(void *); int func_0898362C(void *); int func_08981508(int*, char*, Addr); int func_08981348(int*, char*, Addr); int func_08975B90(struct S*, char*, Addr);
int func_08975CB4(struct S* s, int a, int b){ char buf[0x30]; int r; if (s->f0 == 0x12 && func_089834A8(&s->f28) != 0) { if (func_0898362C(&s->f28) != 0) r = func_08981508(&s->fC8, buf, b); else r = func_08981348(&s->fC8, buf, b); if (r != 0) return func_08975B90(s, buf, a); } return func_08975B90(s, 0, a); }
