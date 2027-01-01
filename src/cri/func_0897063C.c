#include "game/addr.h"

struct B { char p[0x18]; int f18; }; struct S { int f0; char p[4]; char f8[0x18]; int f20, f24, f28; char q[4]; int f30; }; void func_08972A78(int, int, void*, Addr); struct B* func_08974404(Addr); void func_0896FF04(void*, int, int, int); unsigned int strlen(const char*);
Addr func_0897063C(int a, int b, struct S* s, int c){ struct B* x; func_08972A78(a, b, s->f8, 0); x = func_08974404(s->f24); if (x != 0 && (unsigned int)(x->f18 - 4) < 2) { s->f0 = 2; s->f30 = 0; s->f28 = s->f20; return c; } s->f0 = 1; s->f28 = c; func_0896FF04(s->f8, b, c, 0x100); return c + strlen((const char*)AS_POINTER(s->f28)) + 1; }
