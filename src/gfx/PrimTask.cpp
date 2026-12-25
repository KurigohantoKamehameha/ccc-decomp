#include "game/mem_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/prim_task_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

struct C {
    char pad[0x44];
    void *vt;
};

extern "C" {
extern C *g_PrimTask;
}

void PrimTask_Create(void)
{
    C *result = 0;
    C *task = (C *)Mem_New(0x48);
    if (task) {
        Task_Ctor((Task *)task, 0);
        task->vt = D_08A2D4B0;
        Task_AddChild((Task *)g_RootTask, (Task *)task);
        Task_SetPriority((Task *)task, 4);
        result = task;
    }
    g_PrimTask = result;
}

void PrimTask_Dtor(int task, unsigned int flag)
{
    if (task != 0) {
        *(unsigned char **)(task + 0x44) = (unsigned char *)&D_08A2D4B0;
        *(unsigned char *)(task + 0x34) = 1;
        Task_Dtor((Task *)task, 0);
        if ((flag & 1) != 0) {
            Mem_Free((void *)task);
        }
    }
}

void PrimTask_Update(void)
{
}

void PrimTask_Draw(int a, int b, int c, int d)
{
    GfxCmd_FlushBack(a, b, c, d);
}
