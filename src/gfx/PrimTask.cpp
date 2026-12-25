#include "game/mem_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/prim_task_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern int GfxCmd_FlushBack(int, int, int, int);
}

struct C {
    char pad[0x44];
    void *vt;
};

extern "C" {
extern C *g_PrimTask;
}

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

void PrimTask_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&D_08A2D4B0;
        *(unsigned char *)(param_1 + 0x34) = 1;
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}

void PrimTask_Update(void)
{
}

void PrimTask_Draw(int a, int b, int c, int d)
{
    GfxCmd_FlushBack(a, b, c, d);
}
