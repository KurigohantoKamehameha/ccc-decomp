#include "game/stl.h"
struct Ev { int key; int a; int b; int c; int d; };
struct S { char p[0x98]; int f98; char q[0x11D8 - 0x9C]; List<Ev> l; };
extern "C" void func_08866B28(S *, int, int, int, int);
extern "C" int func_088669A4(S *s){ if (s && s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_08866B28(s, e.a, e.b, e.c, e.d); it = s->l.erase(it); } else ++it; } } return 0; }
