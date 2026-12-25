#include "game/mem_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/save.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/trail_strip.h"
#include "game/trail_strip_funcs.h"
#include "game/trail_task_funcs.h"
#include "game/trail_task_globals.h"
#include "game/vec.h"

extern "C" {
extern int **g_RenderQueue;
}

struct O {
    char p[0x44];
    void *vt;
    char q[8];
    char strip[0x220];
    void *target;
    int f274;
};

void *TrailTask_Ctor(void *task, Vec3WA *target, int texture, int color, float width)
{
    Task_Ctor((Task *)((O *)task), 0);
    ((O *)task)->vt = TrailTask_vtable;
    TrailStrip_Create(width, (TrailStripView *)(((O *)task)->strip), target, texture, color);
    ((O *)task)->target = (void *)target;
    ((O *)task)->f274 = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)((O *)task));
    Task_SetPriority((Task *)((O *)task), 6);
    return ((O *)task);
}

struct UpdateView {
    char pad[0x50];
    TrailStrip strip;
    char pad2[0x270 - 0x50 - sizeof(TrailStrip)];
    Vec3W *target;
};

void TrailTask_Update(void *taskArg)
{
    UpdateView *task = (UpdateView *)taskArg;
    if (!(*(int *)&g_GameState))
        TrailStrip_AddPoint(&task->strip, task->target);
}

void TrailTask_Draw(int task)
{
    int *cmd;
    int *colorCmd;

    RenderQueue_Select(1);
    colorCmd = *g_RenderQueue;
    (*(int *)((char *)colorCmd + 0)) = 0x1C;
    (*(int **)((char *)colorCmd + 4)) = (int *)0xFF9B9B9B;
    *g_RenderQueue += 2;
    **g_RenderQueue = 0;
    cmd = *g_RenderQueue;
    (*(int *)((char *)cmd + 0)) = 0x1B;
    (*(int **)((char *)cmd + 4)) = (int *)&TrailStrip_DrawNow;
    (*(int *)((char *)cmd + 8)) = (int)(task + 0x50);
    *g_RenderQueue += 3;
    **g_RenderQueue = 0;
}

struct T {
    char pad[0x44];
    void *vt;
};

void TrailTask_Dtor(void *task, int flags)
{
    if ((T *)task) {
        ((T *)task)->vt = TrailTask_vtable;
        Task_Dtor((Task *)((T *)task), 0);
        if (flags & 1)
            Mem_Free((T *)task);
    }
}
