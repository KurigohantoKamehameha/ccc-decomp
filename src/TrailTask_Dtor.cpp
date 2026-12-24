#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/trail_task_funcs.h"

struct T {
    char pad[0x44];
    void *vt;
};

extern "C" char TrailTask_vtable[1];

void TrailTask_Dtor(void *t, int f)
{
    if ((T *)t) {
        ((T *)t)->vt = TrailTask_vtable;
        Task_Dtor((Task *)((T *)t), 0);
        if (f & 1)
            Mem_Free((T *)t);
    }
}
