#include "game/backlog.h"
#include "game/backlog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"

extern "C" {
extern char Backlog_vtable[1];
extern void *g_RootTask;
void Task_Ctor(struct Backlog *, int);
void Task_AddChild(void *, struct Backlog *);

Backlog *Backlog_Ctor(Backlog *o)
{
    Task_Ctor(o, 0);
    o->vtable = Backlog_vtable;
    ScrollBar_Ctor((ScrollBar *)o->bar);
    o->log = 0;
    o->lineHeight = 16.0f;
    o->scroll = 33.0f;
    o->scrollOffset = 0.0f;
    o->state = 0;
    o->lastLineKind = -1;
    Task_AddChild(g_RootTask, o);
    Task_SetPriority(o, 4);
    return o;
}
}
