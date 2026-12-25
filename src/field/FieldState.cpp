#include "game/demo_state_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/field_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/game_flags.h"
#include "game/game_over_state_funcs.h"
#include "game/heap_funcs.h"
#include "game/save.h"
#include "game/title_state_funcs.h"

extern "C" {
extern int FieldState_vtable;
}

void *FieldState_Ctor(void *state, int skipNext)
{
    (*(int **)((char *)state + 0)) = &FieldState_vtable;
    (*(signed char *)((char *)state + 4)) = (signed char)(skipNext & 0xFF);
    return state;
}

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

void FieldState_Dtor(void *stateArg, int flags)
{
    T *state = (T *)stateArg;
    if (state) {
        state->vt = FlowState_vtable;
        if (flags & 1) {
            R<T> holder(state);
            Heap_FreeOrFail(Heap_Get(3), holder.p);
        }
    }
}

struct S1;

struct S1 {
    char pad0[0x4];
    unsigned char f4;
};

int FieldState_Open(void *stateArg)
{
    S1 *state = (S1 *)stateArg;
    int created = FieldScene_Create(state->f4);
    if (created == 0) {
        return 0;
    }
    FieldScene_OpenCurrent();
    return 0x1;
}

int FieldState_UpdateOpen(int a, int b, int c, int d)
{
    if (FieldScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}

void FieldState_Update(void)
{
}

void FieldState_Close(int a, int b, int c, int d)
{
    FieldScene_CloseCurrent(a, b, c, d);
}

int FieldState_UpdateClose(int a, int b, int c, int d)
{
    if (FieldScene_UpdateClose(a, b, c, d))
        return 1;
    return 0;
}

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

template <class T> struct NewNextStateR {
    T *p;

    NewNextStateR() {}
};

template <class T> inline T *Make(NewNextStateR<T> &r)
{
    T *z = 0;
    r.p = z;
    void *m =
        Heap_NewTaggedOrFail(Heap_Get(3), sizeof(T), 2, 16, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
    T *res = r.p;
    if (m)
        res = new (m) T;
    return res;
}

void *FieldState_NewNextState(void)
{
    NewNextStateR<C> rc;
    NewNextStateR<B> rb;
    NewNextStateR<A> ra1;
    NewNextStateR<A> ra0;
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
