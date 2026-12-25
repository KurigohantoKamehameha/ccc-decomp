#include "game/save.h"
#include "game/demo_state_funcs.h"
#include "game/field_state_funcs.h"
#include "game/heap_funcs.h"
extern "C" char D_08A1FAC8[1];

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

void *DemoState_New(void)
{
    g_GameState.nextState = 0;
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FAC8, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
