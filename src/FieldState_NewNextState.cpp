#include "game/save.h"
#include "game/game_flags.h"
#include "game/demo_state_funcs.h"
#include "game/field_state_funcs.h"
#include "game/game_over_state_funcs.h"
#include "game/heap_funcs.h"
#include "game/title_state_funcs.h"
extern "C" char D_08A1FA58[1];

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { GameOverState_Ctor((int **)this); }

    int x[1];
};

struct B {
    B() { DemoState_Ctor((int **)this); }

    int x[1];
};

struct C {
    C() { TitleState_Ctor((int **)this); }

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

void *FieldState_NewNextState(void)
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
