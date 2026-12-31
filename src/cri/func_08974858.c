#include "game/addr.h"
extern char D_08A22518[1]; struct E { unsigned a, b; }; struct S { struct E e[0x1A0/8]; unsigned f1A0; }; unsigned func_08974748(struct S*, int, const char*, unsigned, int);
UAddr func_08974858(struct S* s, int i, int a){ struct E* e = &s->e[i]; unsigned r = func_08974748(s, a, D_08A22518, s->f1A0, 0); e[1].a = r; return e[1].b = (r + s->f1A0 - 1) / s->f1A0 * s->f1A0; }
