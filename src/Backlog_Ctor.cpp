#include "game/backlog.h"
#include "game/backlog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/backlog_globals.h"

extern "C" {

Backlog *Backlog_Ctor(Backlog *o)
{
    Task_Ctor((Task *)o, 0);
    o->vtable = Backlog_vtable;
    ScrollBar_Ctor((ScrollBar *)o->bar);
    o->log = 0;
    o->lineHeight = 16.0f;
    o->scroll = 33.0f;
    o->scrollOffset = 0.0f;
    o->state = 0;
    o->lastLineKind = -1;
    Task_AddChild((Task *)g_RootTask, (Task *)o);
    Task_SetPriority((Task *)o, 4);
    return o;
}
}
