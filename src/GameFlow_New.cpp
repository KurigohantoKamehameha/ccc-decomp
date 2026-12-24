#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08A21124[1];
extern "C" void TitleState_Ctor(void *);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor(this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

extern "C" void *GameFlow_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 16, D_08A21124, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
