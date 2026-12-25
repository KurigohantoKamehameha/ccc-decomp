#include "game/field_state_funcs.h"
#include "game/heap_funcs.h"
#include "game/title_state_funcs.h"

extern "C" char D_08A1FB10[1];

inline void *operator new(unsigned int, void *p)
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

void *TitleState_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FB10, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
