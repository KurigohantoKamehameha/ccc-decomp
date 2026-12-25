#include "game/game_flow_funcs.h"
#include "game/heap_funcs.h"
#include "game/title_state_funcs.h"

extern "C" char D_08A21124[1];

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor((int **)this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

void *GameFlow_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 16, D_08A21124, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
