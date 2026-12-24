#include "game/task_funcs.h"
#include "game/trail_task_funcs.h"
#include "game/trail_strip_funcs.h"
#include "game/task_globals.h"
#include "game/trail_task_globals.h"

extern "C" {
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
}
