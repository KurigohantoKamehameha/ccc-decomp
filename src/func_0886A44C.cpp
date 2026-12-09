#include "game/stl.h"
struct Ev { int key; int a; int b; int c; };
struct S { char p[0x98]; int f98; char q[0x1224 - 0x9C]; List<Ev> l; };
extern "C" void func_0886A5C0(S *, int, int, int);
extern "C" int func_0886A44C(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_0886A5C0(s, e.a, e.c, 0); it = s->l.erase(it); } else ++it; } } return 0; }
