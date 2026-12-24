#include "game/funcs.h"

struct T {
    char pad[0x44];
    void *vt;
};

extern "C" char TrailTask_vtable[1];

extern "C" void TrailTask_Dtor(struct T *t, int f)
{
    if (t) {
        t->vt = TrailTask_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
