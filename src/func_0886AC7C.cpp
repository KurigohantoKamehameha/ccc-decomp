#include "game/stl.h"
struct Ev { int key; int a; int b; float x; float y; float z; int c; };
struct S { char p[0x98]; int f98; char q[0x1230 - 0x9C]; List<Ev> l; };
extern "C" void func_0886AE1C(S *, int, int, int, float, float, float);
extern "C" int func_0886AC7C(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_0886AE1C(s, e.a, e.b, e.c, e.x, e.y, e.z); it = s->l.erase(it); } else ++it; } } return 0; }
