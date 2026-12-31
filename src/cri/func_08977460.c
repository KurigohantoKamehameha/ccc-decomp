#include "game/addr.h"
struct S { int cs; }; void criCs_Enter(Addr); void criCs_Leave(Addr); void func_089774B8(struct S*, int, int);
void func_08977460(struct S* s, int a, int b){ criCs_Enter(s->cs); func_089774B8(s, a, b); criCs_Leave(s->cs); }
