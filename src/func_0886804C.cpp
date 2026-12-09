#include "game/stl.h"
struct Ev { int key; float f; int b; int c; };
struct S { char p[0x98]; int f98; char q[0x11F4 - 0x9C]; List<Ev> l; };
extern "C" void func_088681C0(S *, int, int, float);
extern "C" int func_0886804C(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_088681C0(s, e.b, e.c, e.f); it = s->l.erase(it); } else ++it; } } return 0; }
