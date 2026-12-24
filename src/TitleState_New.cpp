#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08A1FB10[1];
extern "C" void FieldState_Ctor(void *, int);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct A {
    A() { FieldState_Ctor(this, 0); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

extern "C" void *TitleState_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FB10, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
