#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/chara_ids.h"

using namespace vec_ops;

struct GameCameraView : GameCamera {
    void PutAt(Vec3WA *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }
};

inline BattleUnit *Pick(BattleUnit **l, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return l[i];
}

struct UnitList {
    BattleUnit *list[4];

    BattleUnit *Get(const int &i) { return Pick(list, i); }
};

inline float Max(const float &v, const float &lo)
{
    return v < lo ? lo : v;
}

inline void Calc(GameCameraView *o, Vec3WA *eye, Vec3WA *at, const BattleCameraKey &c)
{
    GameCamera_GetUnitPoint(o, c.unit, c.part, (Vec3A *)at, 0.0f, 0.0f, 0.0f);
    at->y = Max(at->y, 0.0f);
    float dist = c.dist, pitch = c.pitch, yaw = c.yaw, roll = c.roll;
    GameCamera_PlaceAround((Camera *)o, eye, at, ((Vec3WA *)&o->shotForward), dist, pitch, yaw, roll);
    if (c.offsetX != 0.0f || c.offsetY != 0.0f || c.offsetZ != 0.0f)
        GameCamera_GetUnitPoint(o, c.unit, c.part, (Vec3A *)at, c.offsetX, c.offsetY, c.offsetZ);
}

void GameCamera_StartKeyShot(GameCameraView *view, int kind)
{
    int b = (int)Battle_Get();
    if (!b)
        return;
    Vec3WA t;
    int who;
    BattleCameraKey p;
    if (kind == CHARA_SABER)
        p = ((Battle *)b)->camera->keys[0];
    else if (kind == CHARA_ARCHER)
        p = ((Battle *)b)->camera->keys[2];
    else if (kind == CHARA_CASTER)
        p = ((Battle *)b)->camera->keys[1];
    else
        p = ((Battle *)b)->camera->keys[0];
    Vec3WA eye, at;
    who = p.unit;
    GameCamera_SetMode(view, 5, 0);
    BattleUnit *a = ((UnitList *)((Battle *)b)->units)->Get(who);
    if (!a)
        return;
    Copy(t, view->eye);
    eye = t;
    view->PutAt(&t);
    at = t;
    BattleUnit_GetForward(a, (Vec3 *)&t);
    (*(Vec3WA *)&view->shotForward) = t;
    Calc(view, &eye, &at, p);
    view->eye = eye;
    view->target = at;
    GameCamera_SetRoll(view, p.cameraRoll);
}
