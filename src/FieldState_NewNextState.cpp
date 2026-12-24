#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/game_flags.h"
extern "C" char D_08A1FA58[1];
extern "C" void GameOverState_Ctor(void *);
extern "C" void DemoState_Ctor(void *);
extern "C" void TitleState_Ctor(void *);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct A {
    A() { GameOverState_Ctor(this); }

    int x[1];
};

struct B {
    B() { DemoState_Ctor(this); }

    int x[1];
};

struct C {
    C() { TitleState_Ctor(this); }

    int x[1];
};

template <class T> struct R {
    T *p;

    R() {}
};

template <class T> inline T *Make(R<T> &r)
{
    T *z = 0;
    r.p = z;
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(T), 2, 16, D_08A1FA58, 0x9E);
    T *res = r.p;
    if (m)
        res = new (m) T;
    return res;
}

extern "C" void *FieldState_NewNextState(void)
{
    R<C> rc;
    R<B> rb;
    R<A> ra1;
    R<A> ra0;
    if (g_GameState.flags & GAME_DEAD_END)
        return Make(ra0);
    switch (g_GameState.nextState) {
    case 1:
        return Make(ra1);
    case 2:
        return Make(rb);
    default:
        return Make(rc);
    }
}
