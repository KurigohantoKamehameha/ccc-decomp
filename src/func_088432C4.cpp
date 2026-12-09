#include "game/stl.h"
struct P { char p[0x160]; int f160; };
struct Ev { P *o; int a; int b; int c; int d; };
struct S { char p[0x137C]; List<Ev> l; };
extern "C" void func_08954C00(P *);
extern "C" void func_088432C4(S *s, int k){ if (s->l.size()) { List<Ev>::iterator it = s->l.begin(); while (it != s->l.end()) { Ev e = *it; if (e.o && e.o->f160 == k) { func_08954C00(e.o); it = s->l.erase(it); } else ++it; } } }
