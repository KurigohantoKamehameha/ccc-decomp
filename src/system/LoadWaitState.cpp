#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/unsized.h"
#include "game/flow_state_globals.h"
#include "game/heap_funcs.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_state_funcs.h"
#include "game/load_wait_state_globals.h"

extern "C" {
extern char s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h[UNSIZED];
}

inline void *operator new(NewSize, void *p)
{
    return p;
}

struct A {
    A() { LoadWaitState_Ctor((REF(int) *)this); }

    int x[4];
};

struct R {
    REF(A) p;

    R(A *q) : p(q) {}
};

void *LoadWaitState_New(void)
{
    A *z = 0;
    R r(z);
    void *mem =
        Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), 4, 2, 0x10, s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h, 0x9E);
    A *state = r.p;
    if (mem)
        state = new (mem) A;
    return state;
}

REF(int) * LoadWaitState_Ctor(REF(int) * state)
{
    *state = (int *)&LoadWaitState_vtable;
    if (LoadWait_Create((int *)&LoadWaitState_vtable) != 0) {
        LoadWait_Open();
    }
    return state;
}

void LoadWaitState_Dtor(unsigned int *state, unsigned int flag)
{
    UAddr heap;

    if (state != (unsigned int *)0x0) {
        *state = (UAddr)&LoadWaitState_vtable;
        LoadWait_Close();
        LoadWait_Destroy();
        *state = (UAddr)&FlowState_vtable;
        if ((flag & 1) != 0) {
            heap = (UAddr)Heap_Get(HEAP_GAME);
            Heap_FreeOrFail((void *)heap, state);
        }
    }
}

int LoadWaitState_Open(void)
{
    return 1;
}

int LoadWaitState_UpdateOpen(void)
{
    return 1;
}

void LoadWaitState_Update(void)
{
}

void LoadWaitState_Close(void)
{
}

int LoadWaitState_UpdateClose(void)
{
    return 1;
}

int LoadWaitState_NewNextState(void)
{
    return 0;
}
