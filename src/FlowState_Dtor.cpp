#include "game/flow_state_funcs.h"
#include "game/mem_funcs.h"

struct T {
    void *vt;
};

extern "C" char FlowState_vtable[1];

void FlowState_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1)
            Mem_Free(t);
    }
}
