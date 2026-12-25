#include "game/flow_state_globals.h"
#include "game/heap_funcs.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_state_funcs.h"
#include "game/load_wait_state_globals.h"

extern "C" {
extern char s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h[1];
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { LoadWaitState_Ctor((int **)this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

void *LoadWaitState_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 0x10, s_p_Game2_Fate_Fate_IePSPlib_System_IePSPMemory_h, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}

int **LoadWaitState_Ctor(int **arg0)
{
    *arg0 = (int *)&LoadWaitState_vtable;
    if (LoadWait_Create((int *)&LoadWaitState_vtable) != 0) {
        LoadWait_Open();
    }
    return arg0;
}

void LoadWaitState_Dtor(unsigned int *param_1, unsigned int param_2)
{
    unsigned int uVar1;

    if (param_1 != (unsigned int *)0x0) {
        *param_1 = (unsigned int)&LoadWaitState_vtable;
        LoadWait_Close();
        LoadWait_Destroy();
        *param_1 = (unsigned int)&FlowState_vtable;
        if ((param_2 & 1) != 0) {
            uVar1 = (unsigned int)Heap_Get(3);
            Heap_FreeOrFail((void *)uVar1, param_1);
        }
    }
    return;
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
