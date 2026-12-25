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

void *TrailTask_Ctor(void *o, Vec3WA *src, int c, int d, float f)
{
    Task_Ctor((Task *)((O *)o), 0);
    ((O *)o)->vt = TrailTask_vtable;
    TrailStrip_Create(f, (TrailStripView *)(((O *)o)->strip), src, c, d);
    ((O *)o)->target = (void *)src;
    ((O *)o)->f274 = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)((O *)o));
    Task_SetPriority((Task *)((O *)o), 6);
    return ((O *)o);
}

struct UpdateView {
    char pad[0x50];
    TrailStrip strip;
    char pad2[0x270 - 0x50 - sizeof(TrailStrip)];
    Vec3W *target;
};

void TrailTask_Update(void *oArg)
{
    UpdateView *update = (UpdateView *)oArg;
    if (!(*(int *)&g_GameState))
        TrailStrip_AddPoint(&update->strip, update->target);
}

void TrailTask_Draw(int arg0)
{
    int *temp_a0;
    int *temp_a2;

    RenderQueue_Select(1);
    temp_a2 = *g_RenderQueue;
    (*(int *)((char *)temp_a2 + 0)) = 0x1C;
    (*(int **)((char *)temp_a2 + 4)) = (int *)0xFF9B9B9B;
    *g_RenderQueue += 2;
    **g_RenderQueue = 0;
    temp_a0 = *g_RenderQueue;
    (*(int *)((char *)temp_a0 + 0)) = 0x1B;
    (*(int **)((char *)temp_a0 + 4)) = (int *)&TrailStrip_DrawNow;
    (*(int *)((char *)temp_a0 + 8)) = (int)(arg0 + 0x50);
    *g_RenderQueue += 3;
    **g_RenderQueue = 0;
}

struct T {
    char pad[0x44];
    void *vt;
};

void TrailTask_Dtor(void *t, int f)
{
    if ((T *)t) {
        ((T *)t)->vt = TrailTask_vtable;
        Task_Dtor((Task *)((T *)t), 0);
        if (f & 1)
            Mem_Free((T *)t);
    }
}
