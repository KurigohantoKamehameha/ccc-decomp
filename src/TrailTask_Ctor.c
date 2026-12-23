struct O { char p[0x44]; void *vt; char q[8]; char f50[0x220]; void *f270; int f274; };
extern char D_08A2D020[1]; extern void *D_08A29A48;
void List_Init(struct O *, int); void TrailStrip_Create(float, void *, void *, int, int); void List_PushBack(void *, struct O *); void Task_SetPriority(struct O *, int);
struct O *TrailTask_Ctor(struct O *o, void *src, int c, int d, float f){ List_Init(o, 0); o->vt = D_08A2D020; TrailStrip_Create(f, o->f50, src, c, d); o->f270 = src; o->f274 = 0; List_PushBack(D_08A29A48, o); Task_SetPriority(o, 6); return o; }
