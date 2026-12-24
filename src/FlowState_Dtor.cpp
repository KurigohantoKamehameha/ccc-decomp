#include "game/flow_state_funcs.h"
#include "game/mem_funcs.h"
#include "game/flow_state_globals.h"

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
