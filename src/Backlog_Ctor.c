#include "game/backlog.h"

extern char D_08A2D340[1]; extern void *D_08A29A48;
void List_Init(struct Backlog *, int); void func_0889C9AC(void *); void List_PushBack(void *, struct Backlog *); void Task_SetPriority(struct Backlog *, int);
struct Backlog *Backlog_Ctor(struct Backlog *o){ List_Init(o, 0); o->vtable = D_08A2D340; func_0889C9AC(o->bar); o->log = 0; o->fF0 = 16.0f; o->scroll = 33.0f; o->scrollOffset = 0.0f; o->state = 0; o->fEC = -1; List_PushBack(D_08A29A48, o); Task_SetPriority(o, 4); return o; }
