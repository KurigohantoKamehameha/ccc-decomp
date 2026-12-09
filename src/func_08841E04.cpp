struct Vec {
    float x, y, z;
    int w;
};
struct Unit {
    char pad[0x30];
    Vec pos;
    char gap[0x12AC];
    void *model;
};
struct Camera {
    char pad[0x48];
    unsigned int flags;
    char gap[0x50C];
    float t;
    int target;
    unsigned char a, b;
    char gap562[0xE];
    Vec pos;
    float yaw, scale;
};
extern "C" Camera *D_08A27468;
extern "C" int func_088F29CC(void *);
extern "C" void func_0884106C(Unit *, Vec *), func_0882FBE0(Camera *, int, void *);
extern "C" float func_08919B6C(Vec *, Vec *);
extern "C" void func_08841E04(Unit *u)
{
    int target = func_088F29CC(u->model);
    if (target) {
        Vec from, to;
        float zero = 0, one = 1;
        to.x = zero;
        to.y = zero;
        to.z = one;
        func_0884106C(u, &from);
        float yaw = func_08919B6C(&to, &from);
        Camera *c = D_08A27468;
        int flag = 0;
        func_0882FBE0(c, 12, 0);
        c->target = target;
        c->t = zero;
        c->a = 0;
        c->b = flag;
        c->pos = u->pos;
        unsigned int flags = c->flags;
        c->yaw = yaw;
        c->scale = one;
        flags |= 0x20;
        c->flags = c->flags | 0x20;
    }
}
