#include "game/stl.h"
struct Ev { int key; unsigned char a; int b; int c; };
struct S { char p[0x98]; int f98; char q[0x11E0 - 0x9C]; List<Ev> l; };
extern "C" void func_088673F8(S *, unsigned char, int, int);
extern "C" int func_08867284(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_088673F8(s, e.a, e.b, e.c); it = s->l.erase(it); } else ++it; } } return 0; }
