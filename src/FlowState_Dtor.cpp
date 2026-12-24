#include "game/funcs.h"

struct T {
    void *vt;
};

extern "C" char FlowState_vtable[1];

extern "C" void FlowState_Dtor(struct T *t, int f)
{
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1)
            Mem_Free(t);
    }
}
