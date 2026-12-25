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
extern char D_08A1FA58[1];
}

void *FieldState_Ctor(void *arg0, int arg1)
{
    (*(int **)((char *)arg0 + 0)) = &FieldState_vtable;
    (*(signed char *)((char *)arg0 + 4)) = (signed char)(arg1 & 0xFF);
    return arg0;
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

void FieldState_Dtor(void *tArg, int f)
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

struct S1;

struct S1 {
    char pad0[0x4];
    unsigned char f4;
};

int FieldState_Open(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    int r0 = FieldScene_Create(p0->f4);
    if (r0 == 0) {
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
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(T), 2, 16, D_08A1FA58, 0x9E);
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
