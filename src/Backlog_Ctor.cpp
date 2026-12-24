#include "game/backlog.h"

extern "C" {
extern char Backlog_vtable[1];
extern void *g_RootTask;
void Task_Ctor(struct Backlog *, int);
void ScrollBar_Ctor(void *);
void Task_AddChild(void *, struct Backlog *);
void Task_SetPriority(struct Backlog *, int);

struct Backlog *Backlog_Ctor(struct Backlog *o)
{
    Task_Ctor(o, 0);
    o->vtable = Backlog_vtable;
    ScrollBar_Ctor(o->bar);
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
