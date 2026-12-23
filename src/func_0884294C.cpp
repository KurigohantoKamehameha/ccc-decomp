#include "game/stl.h"
struct P;
struct Ev { P *o; int a; int b; int c; int d; };
struct S { char p[0x137C]; List<Ev> l; };
extern "C" int func_08956840(P *); extern "C" void func_08954C00(P *); extern "C" void List_ClearNoFail_0899FEF8(List<Ev> *);
extern "C" void func_0884294C(S *s){ if (s->l.size()) { List<Ev>::iterator it; for (it = s->l.begin(); it != s->l.end(); it++) { Ev e = *it; if (func_08956840(e.o)) func_08954C00(e.o); } List_ClearNoFail_0899FEF8(&s->l); } }
