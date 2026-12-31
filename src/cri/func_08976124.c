#include "game/ref.h"
#include "game/addr.h"

struct P { int a, b, c; REF(void) buf; int one; int zero; short x; }; int func_08976038(Addr, struct P*, Addr);
int func_08976124(int h, int a, int b, int c, int d){ struct P p; char buf[32]; p.a = a; p.b = b; p.c = c; p.buf = buf; p.one = 1; p.zero = 0; p.x = 0x4650; return func_08976038(h, &p, d); }
