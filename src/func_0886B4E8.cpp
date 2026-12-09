#include "game/stl.h"
struct Ev { int key; int a; float f; int c; int d; };
struct S { char p[0x98]; int f98; char q[0x1234 - 0x9C]; List<Ev> l; };
extern "C" void func_0886B664(S *, int, int, int, float);
extern "C" int func_0886B4E8(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_0886B664(s, e.a, e.c, e.d, e.f); it = s->l.erase(it); } else ++it; } } return 0; }
