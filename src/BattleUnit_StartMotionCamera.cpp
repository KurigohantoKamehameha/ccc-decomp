#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;
extern "C" int CamBank_Find(void *);
extern "C" void BattleUnit_GetForward(BattleUnit *, Vec3W *), GameCamera_SetMode(GameCamera *, int, void *);
extern "C" float Vec3_YawDiff(Vec3W *, Vec3W *);

extern "C" void BattleUnit_StartMotionCamera(BattleUnit *unit, int arg1)
{
    int target = CamBank_Find(((void *)unit->camBank));
    if (target) {
        Vec3W from, to;
        float zero = 0, one = 1;
        to.x = zero;
        to.y = zero;
        to.z = one;
        BattleUnit_GetForward(unit, &from);
        float yaw = Vec3_YawDiff(&to, &from);
        GameCamera *c = g_Camera;
        int flag = 0;
        GameCamera_SetMode(c, 12, 0);
        c->camAnim = target;
        c->camAnimTime = zero;
        c->camAnimPaused = 0;
        c->camAnimLoop = flag;
        c->moveTarget = (*(Vec3W *)&unit->position);
        unsigned int flags = c->flags;
        c->moveYaw = yaw;
        c->moveScale = one;
        flags |= 0x20;
        c->flags = c->flags | 0x20;
    }
}
