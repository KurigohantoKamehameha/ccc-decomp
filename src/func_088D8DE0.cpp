struct Vec { float x, y, z; int w; };
struct Camera { char pad[0x48]; unsigned int flags; char gap[0x50C]; float t; int target; unsigned char a, b; char gap562[0xE]; Vec pos; float yaw, scale; };
struct O { char pad[0x1C0]; void *list; };
extern "C" Camera *D_08A27468;
extern "C" int func_088F29CC(void *, int);
extern "C" void func_0882FBE0(Camera *, int, void *);
extern "C" int func_088D6718(void *, int);
extern "C" void **func_088D67B8(void *, int);
extern "C" void func_088D8DE0(O *o, int idx, Vec *pos, float yaw)
{
    if (func_088D6718(o->list, 6) < idx) return;
    void *u = *func_088D67B8(o->list, idx);
    if (!u) return;
    int target = func_088F29CC(u, 0);
    if (target) {
        Camera *c = D_08A27468;
        int flag = 0;
        func_0882FBE0(c, 12, 0);
        c->target = target;
        c->t = 0.0f;
        c->a = 0;
        c->b = flag;
        c->pos = *pos;
        c->yaw = yaw;
        c->scale = 1.0f;
        c->flags = c->flags | 0x20;
    }
}
