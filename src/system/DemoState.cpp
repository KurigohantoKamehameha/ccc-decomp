#include "game/demo_scene_funcs.h"
#include "game/demo_state_funcs.h"
#include "game/field_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/heap_funcs.h"
#include "game/save.h"

extern "C" {
extern int DemoState_vtable;
}

int **DemoState_Ctor(int **state)
{
    *state = &DemoState_vtable;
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
    Heap_FreeOrFail(Heap_Get(HEAP_GAME), p);
}

struct T {
    void *vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(HEAP_GAME), p); }
};

void DemoState_Dtor(void *stateArg, int flag)
{
    T *state = (T *)stateArg;
    if (state) {
        state->vt = FlowState_vtable;
        if (flag & 1) {
            R<T> r(state);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), r.p);
        }
    }
}

int DemoState_Open(void)
{
    int created = DemoScene_Create();
    if (created == 0) {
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
    int done = DemoScene_UpdateClose();
    if (done == 0) {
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
    void *mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), 8, 2, 0x10, HEAP_FILE, 0x9E);
    A *state = r.p;
    if (mem)
        state = new (mem) A;
    return state;
}
