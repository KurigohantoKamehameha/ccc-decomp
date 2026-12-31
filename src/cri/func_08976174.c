#include "game/ref.h"
#include "game/addr.h"

struct P { int a, b, c; REF(void) buf; int one; int f14; short x; }; int func_08975EF0(void*); int func_08976038(void*, struct P*, Addr);
int func_08976174(void* s, int a, int b, int c, int d){ struct P p; char buf[32]; int k = func_08975EF0(s); if (k != 1) return 0; p.a = a; p.b = b; p.c = 0; p.buf = buf; p.f14 = c; p.one = k; p.x = 0x4944; return func_08976038(s, &p, d); }
