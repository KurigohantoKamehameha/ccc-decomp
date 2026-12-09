#include "game/stl.h"
struct Ev { int id; unsigned int flags; int b; int c; int d; };
struct S { char p[0x137C]; List<Ev> l; };
extern "C" void func_08848B48(S *, int, int, int, int); extern "C" int func_08956840(int);
extern "C" void func_08842AEC(S *s){ if (s->l.size()) { List<Ev>::iterator it = s->l.begin(); while (it != s->l.end()) { Ev e = *it; if (e.flags & 2) func_08848B48(s, e.id, e.c, -1, e.b); if (!func_08956840(e.id)) it = s->l.erase(it); else ++it; } } }
