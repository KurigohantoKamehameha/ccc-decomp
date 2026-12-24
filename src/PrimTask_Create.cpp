#include "game/funcs.h"
#include "game/mem_funcs.h"
#include "game/prim_task_funcs.h"

struct C {
    char pad[0x44];
    void *vt;
};

extern "C" void Task_SetPriority(C *, int);
extern "C" char D_08A2D4B0[];
extern "C" void *g_RootTask;
extern "C" C *g_PrimTask;

void PrimTask_Create(void)
{
    C *r = 0;
    C *p = (C *)Mem_New(0x48);
    if (p) {
        Task_Ctor(p, 0);
        p->vt = D_08A2D4B0;
        Task_AddChild((int)(g_RootTask), (int)(p));
        Task_SetPriority(p, 4);
        r = p;
    }
    g_PrimTask = r;
}
