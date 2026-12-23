struct O { char p[0x44]; void *vt; char q[0x50 - 0x48]; char f50[0xE0 - 0x50]; int fE0; int fE4; int fE8; int fEC; float fF0; float fF4; float fF8; };
extern char D_08A2D340[1]; extern void *D_08A29A48;
void List_Init(struct O *, int); void func_0889C9AC(void *); void List_PushBack(void *, struct O *); void Task_SetPriority(struct O *, int);
struct O *Backlog_Ctor(struct O *o){ List_Init(o, 0); o->vt = D_08A2D340; func_0889C9AC(o->f50); o->fE0 = 0; o->fF0 = 16.0f; o->fF4 = 33.0f; o->fF8 = 0.0f; o->fE8 = 0; o->fEC = -1; List_PushBack(D_08A29A48, o); Task_SetPriority(o, 4); return o; }
