#include "game/vec.h"

struct Camera { char pad[0x48]; unsigned int flags; char gap[0x50C]; float t; int target; unsigned char a, b; char gap562[0xE]; Vec3W pos; float yaw, scale; };
struct V : Vec3W { V(float a, float b, float c) { x = a; y = b; z = c; } };
struct O { char pad[0x1C0]; void *list; };
extern "C" Camera *D_08A27468;
extern "C" int func_088F29CC(void *, int);
extern "C" void func_0882FBE0(Camera *, int, void *);
extern "C" int EventRes_GetCount(void *, int);
extern "C" void **EventRes_GetCamBank(void *, int);
extern "C" void Event_PlayCamera(O *o, int idx)
{
    if (EventRes_GetCount(o->list, 6) < idx) return;
    void *u = *EventRes_GetCamBank(o->list, idx);
    if (!u) return;
    int target = func_088F29CC(u, 0);
    if (target) {
        float zero = 0;
        V pos(zero, zero, zero);
        Camera *c = D_08A27468;
        int flag = 0;
        func_0882FBE0(c, 12, 0);
        c->target = target;
        c->t = zero;
        c->a = 0;
        c->b = flag;
        c->pos = pos;
        c->yaw = zero;
        c->scale = 1.0f;
        c->flags = c->flags | 0x20;
    }
}
