#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08A1FA90[1];
extern "C" int GameOver_GetResult(void);
extern "C" void TitleState_Ctor(void *);
extern "C" void FieldState_Ctor(void *, int);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor(this); }

    int x[1];
};

struct B {
    B(int f) { FieldState_Ctor(this, f); }

    int x[2];
};

template <class T> struct R {
    T *p;

    R() {}

    R(T *q) : p(q) {}
};

extern "C" void *GameOverState_NewNextState(void)
{
    R<A> ra;
    R<B> rb;
    if (GameOver_GetResult() == 0) {
        B *z = 0;
        rb.p = z;
        void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 16, D_08A1FA90, 0x9E);
        B *res = rb.p;
        if (m)
            res = new (m) B(0);
        return res;
    } else {
        A *z = 0;
        ra.p = z;
        void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 16, D_08A1FA90, 0x9E);
        A *res = ra.p;
        if (m)
            res = new (m) A;
        return res;
    }
}
