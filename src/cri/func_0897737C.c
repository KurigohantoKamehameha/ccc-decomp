#include "game/addr.h"
struct S { int cs; }; void criCs_Enter(Addr); void criCs_Leave(Addr); void func_089773C4(struct S*, Addr);
void func_0897737C(struct S* s, int a){ criCs_Enter(s->cs); func_089773C4(s, a); criCs_Leave(s->cs); }
