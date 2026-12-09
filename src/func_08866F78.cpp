#include "game/stl.h"
struct Ev { int key; int a; int b; float x; float y; int e; };
struct S { char p[0x98]; int f98; char q[0x11DC - 0x9C]; List<Ev> l; };
extern "C" void func_08867108(S *, int, int, int, float, float);
extern "C" int func_08866F78(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_08867108(s, e.a, e.b, e.e, e.x, e.y); it = s->l.erase(it); } else ++it; } } return 0; }
