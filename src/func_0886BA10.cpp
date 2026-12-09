#include "game/stl.h"
struct Ev { int key; int a; int b; int c; int d; int e; };
struct S { char p[0x98]; int f98; char q[0x123C - 0x9C]; List<Ev> l; };
extern "C" void func_0886BB80(S *, int, int, int, int, int);
extern "C" int func_0886BA10(S *s){ if (s->l.size()) { List<Ev>::iterator it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_0886BB80(s, e.a, e.b, e.c, e.d, e.e); it = s->l.erase(it); } else ++it; } } return 0; }
