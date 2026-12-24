struct O { char p[0x44]; void *vt; char q[8]; char strip[0x220]; void *target; int f274; };
extern char TrailTask_vtable[1]; extern void *g_TaskList;
void List_Init(struct O *, int); void TrailStrip_Create(float, void *, void *, int, int); void List_PushBack(void *, struct O *); void Task_SetPriority(struct O *, int);
struct O *TrailTask_Ctor(struct O *o, void *src, int c, int d, float f){ List_Init(o, 0); o->vt = TrailTask_vtable; TrailStrip_Create(f, o->strip, src, c, d); o->target = src; o->f274 = 0; List_PushBack(g_TaskList, o); Task_SetPriority(o, 6); return o; }
