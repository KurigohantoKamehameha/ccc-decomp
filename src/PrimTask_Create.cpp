#include "game/mem_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/task_funcs.h"
#include "game/prim_task_globals.h"
#include "game/task_globals.h"

struct C {
    char pad[0x44];
    void *vt;
};

extern "C" C *g_PrimTask;

void PrimTask_Create(void)
{
    C *r = 0;
    C *p = (C *)Mem_New(0x48);
    if (p) {
        Task_Ctor((Task *)p, 0);
        p->vt = D_08A2D4B0;
        Task_AddChild((Task *)g_RootTask, (Task *)p);
        Task_SetPriority((Task *)p, 4);
        r = p;
    }
    g_PrimTask = r;
}
