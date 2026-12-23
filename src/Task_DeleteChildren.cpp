#include "game/stl.h"
struct Obj { char p[0x44]; virtual void v0(int); };
struct S { int a; List<Obj *> l; char p[0xD]; unsigned char f15[16]; };
extern "C" void Task_DeleteChildren(S *s){ int i; while (s->l.size()) { List<Obj *>::iterator it = s->l.end(); --it; if (*it) (*it)->v0(3); } for (i = 0; i < 8; i++) s->f15[i * 2] = 0; }
