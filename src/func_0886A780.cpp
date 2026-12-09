#include "game/stl.h"
struct Ev { int key; int a; int b; int c; };
struct S { char p[0x98]; int f98; char q[0x1228 - 0x9C]; List<Ev> l; };
extern "C" void func_0886A8F4(S *, int, int, int);
extern "C" int func_0886A780(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_0886A8F4(s, e.a, e.b, e.c); it = s->l.erase(it); } else ++it; } } return 0; }
