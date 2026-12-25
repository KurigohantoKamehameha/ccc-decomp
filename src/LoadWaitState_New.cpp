#include "game/heap_funcs.h"
#include "game/load_wait_state_funcs.h"

extern "C" char s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h[1];

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { LoadWaitState_Ctor((int **)this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

void *LoadWaitState_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 0x10, s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
