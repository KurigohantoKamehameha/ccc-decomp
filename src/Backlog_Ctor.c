#include "game/backlog.h"

extern char Backlog_vtable[1]; extern void *g_TaskList;
void List_Init(struct Backlog *, int); void ScrollBar_Ctor(void *); void List_PushBack(void *, struct Backlog *); void Task_SetPriority(struct Backlog *, int);
struct Backlog *Backlog_Ctor(struct Backlog *o){ List_Init(o, 0); o->vtable = Backlog_vtable; ScrollBar_Ctor(o->bar); o->log = 0; o->lineHeight = 16.0f; o->scroll = 33.0f; o->scrollOffset = 0.0f; o->state = 0; o->lastLineKind = -1; List_PushBack(g_TaskList, o); Task_SetPriority(o, 4); return o; }
