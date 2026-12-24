extern "C" {
struct O {
    char p[0x44];
    void *vt;
    char q[8];
    char strip[0x220];
    void *target;
    int f274;
};

extern char TrailTask_vtable[1];
extern void *g_RootTask;
void Task_Ctor(struct O *, int);
void TrailStrip_Create(float, void *, void *, int, int);
void Task_AddChild(void *, struct O *);
void Task_SetPriority(struct O *, int);

struct O *TrailTask_Ctor(struct O *o, void *src, int c, int d, float f)
{
    Task_Ctor(o, 0);
    o->vt = TrailTask_vtable;
    TrailStrip_Create(f, o->strip, src, c, d);
    o->target = src;
    o->f274 = 0;
    Task_AddChild(g_RootTask, o);
    Task_SetPriority(o, 6);
    return o;
}
}
