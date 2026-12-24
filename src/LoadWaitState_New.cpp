#include "game/funcs.h"
#include "game/protos.h"
extern "C" char s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h[1];
extern "C" void LoadWaitState_Ctor(void *);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct A {
    A() { LoadWaitState_Ctor(this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

extern "C" void *LoadWaitState_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 0x10, s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
