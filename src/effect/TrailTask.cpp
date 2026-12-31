#include "game/ref.h"
#include "game/addr.h"
#include "game/mem_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/save.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/trail_strip.h"
#include "game/trail_strip_funcs.h"
#include "game/trail_task_funcs.h"
#include "game/trail_task_globals.h"
#include "game/vec.h"
#include "game/render_queue.h"

struct TrailTask {
    char pad0[0x44];
    REF(void) vt;
    char pad48[0x8];
    TrailStrip strip;
    char pad250[0x270 - 0x50 - sizeof(TrailStrip)];
    REF(Vec3W) target;
    int f274;
};

void *TrailTask_Ctor(void *taskArg, Vec3WA *target, int color, int edgeColor, float width)
{
    TrailTask *task = (TrailTask *)taskArg;
    Task_Ctor((Task *)task, 0);
    task->vt = TrailTask_vtable;
    TrailStrip_Create(width, (TrailStripView *)&task->strip, target, color, edgeColor);
    task->target = (Vec3W *)target;
    task->f274 = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)task);
    Task_SetPriority((Task *)task, 6);
    return task;
}

void TrailTask_Update(void *taskArg)
{
    TrailTask *task = (TrailTask *)taskArg;
    if (!(*(int *)&g_GameState))
        TrailStrip_AddPoint(&task->strip, task->target);
}

void TrailTask_Draw(Addr task)
{
    int *cmd;
    int *colorCmd;

    RenderQueue_Select(RENDER_QUEUE_OVERLAY);
    colorCmd = (int *)*g_RenderQueue;
    colorCmd[0] = QUEUE_AMBIENT;
    colorCmd[1] = 0xFF9B9B9B;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
    cmd = (int *)*g_RenderQueue;
    cmd[0] = QUEUE_CALLBACK;
    cmd[1] = (Addr)&TrailStrip_DrawNow;
    cmd[2] = (Addr) & ((TrailTask *)task)->strip;
    *g_RenderQueue += 12;
    *(int *)*g_RenderQueue = 0;
}

void TrailTask_Dtor(void *task, int flags)
{
    if (task) {
        ((TrailTask *)task)->vt = TrailTask_vtable;
        Task_Dtor((Task *)task, 0);
        if (flags & 1)
            Mem_Free(task);
    }
}
