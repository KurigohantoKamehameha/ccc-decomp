#include "game/vec.h"
#include "game/battle_unit.h"
struct Camera {
    char pad[0x48];
    unsigned int flags;
    char gap[0x50C];
    float t;
    int target;
    unsigned char a, b;
    char gap562[0xE];
    Vec3W pos;
    float yaw, scale;
};
extern "C" Camera *g_Camera;
extern "C" int CamBank_Find(void *);
extern "C" void BattleUnit_GetForward(BattleUnit *, Vec3W *), GameCamera_SetMode(Camera *, int, void *);
extern "C" float Vec3_YawDiff(Vec3W *, Vec3W *);
extern "C" void BattleUnit_StartMotionCamera(BattleUnit *u)
{
    int target = CamBank_Find(((void *)u->camBank));
    if (target) {
        Vec3W from, to;
        float zero = 0, one = 1;
        to.x = zero;
        to.y = zero;
        to.z = one;
        BattleUnit_GetForward(u, &from);
        float yaw = Vec3_YawDiff(&to, &from);
        Camera *c = g_Camera;
        int flag = 0;
        GameCamera_SetMode(c, 12, 0);
        c->target = target;
        c->t = zero;
        c->a = 0;
        c->b = flag;
        c->pos = (*(Vec3W *)&u->position);
        unsigned int flags = c->flags;
        c->yaw = yaw;
        c->scale = one;
        flags |= 0x20;
        c->flags = c->flags | 0x20;
    }
}
