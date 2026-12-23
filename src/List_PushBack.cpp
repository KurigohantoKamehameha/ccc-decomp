#include "game/stl.h"
struct S; struct E8 { int a; int b; };
struct B2 { unsigned char a; bool b; };
struct T { char p0[0x10]; S *reg; char p14[0x14]; E8 e[2]; };
struct S { int a; List<T *> l; List<T *>::iterator i1, i2; int f10; B2 f14[8]; int p24; E8 e[2]; };
extern "C" void Task_UpdatePriorityMask(S *, int, unsigned char);
extern "C" void List_PushBack(S *s, T *x){ int i, j; s->l.push_back(x); s->i1 = s->l.end(); s->i2 = s->l.end(); x->reg = s;
 for (i = 0; i < 2; i++) { x->e[i].a = s->e[i].a; for (j = 0; j < 8; j++) { s->f14[j].b = s->f14[j].b | (j == x->e[i].a); Task_UpdatePriorityMask(s, j, s->f14[j].b); } } }
