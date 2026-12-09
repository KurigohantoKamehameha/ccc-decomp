#include "game/stl.h"
struct Ev { int key; float f; int c; };
struct S { char p[0x98]; int f98; char q[0x11FC - 0x9C]; List<Ev> l; };
extern "C" void func_08868758(S *, int, float);
extern "C" int func_088685EC(S *s){ if (s->l.size()) { List<Ev>::iterator it; it = s->l.begin(); while (it != s->l.end()) { if ((*it).key == s->f98) { Ev e = *it; func_08868758(s, e.c, e.f); it = s->l.erase(it); } else ++it; } } return 0; }
