#include "game/demo_scene_funcs.h"
#include "game/demo_state_funcs.h"
#include "game/field_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/heap_funcs.h"
#include "game/save.h"

extern "C" {
extern int DemoState_vtable;
extern char D_08A1FAC8[1];
}

int **DemoState_Ctor(int **arg0)
{
    *arg0 = &DemoState_vtable;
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

void DemoState_Dtor(void *tArg, int f)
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

int DemoState_Open(void)
{
    int r0 = DemoScene_Create();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Open();
    return 0x1;
}

int DemoState_UpdateOpen(int a, int b, int c, int d)
{
    if (DemoScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}

void DemoState_Update(void)
{
}

void DemoState_Close(int a, int b, int c, int d)
{
    DemoScene_Close(a, b, c, d);
}

int DemoState_UpdateClose(void)
{
    int r0 = DemoScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Destroy();
    return 0x1;
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { FieldState_Ctor(this, 0); }

    int x[4];
};

struct NewR {
    A *p;

    NewR(A *q) : p(q) {}
};

void *DemoState_New(void)
{
    g_GameState.nextState = 0;
    A *z = 0;
    NewR r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FAC8, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}
