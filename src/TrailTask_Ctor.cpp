struct Vec3WA;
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

void *TrailTask_Ctor(void *o, Vec3WA *src, int c, int d, float f)
{
    Task_Ctor((O *)o, 0);
    ((O *)o)->vt = TrailTask_vtable;
    TrailStrip_Create(f, ((O *)o)->strip, (void *)src, c, d);
    ((O *)o)->target = (void *)src;
    ((O *)o)->f274 = 0;
    Task_AddChild(g_RootTask, (O *)o);
    Task_SetPriority((O *)o, 6);
    return ((O *)o);
}
}
