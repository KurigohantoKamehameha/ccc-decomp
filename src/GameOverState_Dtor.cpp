#include "game/game_over_state_funcs.h"
#include "game/heap_funcs.h"
#include "game/flow_state_globals.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct P2 {
    int x;
    static void operator delete(void *p);
};

inline void P2::operator delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

struct T {
    void *vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(3), p); }
};

void GameOverState_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1) {
            R<T> r(t);
            Heap_FreeOrFail(Heap_Get(3), r.p);
        }
    }
}
