#include "game/ref.h"
#include "game/flow_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/mem_funcs.h"

struct T {
    REF(void) vt;
};

void FlowState_Dtor(void *stateArg, int flags)
{
    T *state = (T *)stateArg;
    if (state) {
        state->vt = FlowState_vtable;
        if (flags & 1)
            Mem_Free(state);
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
