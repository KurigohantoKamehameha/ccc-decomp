#include "game/flow_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/mem_funcs.h"

struct T {
    void *vt;
};

void FlowState_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1)
            Mem_Free(t);
    }
}

int FlowState_OpenDefault(void)
{
    return 1;
}

int FlowState_UpdateOpenDefault(void)
{
    return 1;
}

void FlowState_CloseDefault(void)
{
}

int FlowState_UpdateCloseDefault(void)
{
    return 1;
}

int FlowState_ReturnFalse(void)
{
    return 0;
}
