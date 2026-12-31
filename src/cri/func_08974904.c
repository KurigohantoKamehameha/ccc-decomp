#include "game/addr.h"
struct E { int a, b; }; struct S { char pad[8]; struct E e[1]; };
Addr func_08974904(struct S* p, int i){ return p->e[i].b; }
