#include "game/ref.h"
#include "game/addr.h"
#include "game/gfx_cmd_funcs.h"
#include "game/mem_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/prim_task_globals.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern REF(Task) g_PrimTask;
}

void PrimTask_Create(void)
{
    Task *result = 0;
    Task *task = (Task *)Mem_New(0x48);
    if (task) {
        Task_Ctor(task, 0);
        *(REF(void) *)((char *)task + 0x44) = D_08A2D4B0;
        Task_AddChild((Task *)g_RootTask, task);
        Task_SetPriority(task, 4);
        result = task;
    }
    g_PrimTask = result;
}

void PrimTask_Dtor(Addr task, unsigned int flag)
{
    if (task != 0) {
        *(REF(unsigned char) *)(task + 0x44) = (unsigned char *)&D_08A2D4B0;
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
