#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"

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

extern "C" {
void BattleUnit_GetForward(BattleUnit *, Vec3WA *);
void GameCamera_GetUnitPoint(GameCameraView *, int, int, Vec3WA *, float, float, float);
void GameCamera_PlaceAround(GameCameraView *, Vec3WA *, Vec3WA *, Vec3WA *, float, float, float, float);
void GameCamera_SetRoll(GameCameraView *, float);
void GameCamera_SetMode(GameCameraView *, int, int);
}

inline float MaxR(const float &v, const float &lo)
{
    return v < lo ? lo : v;
}

inline void Calc(GameCameraView *o, Vec3WA *eye, Vec3WA *at, const BattleCameraKey &c)
{
    GameCamera_GetUnitPoint(o, c.unit, c.part, at, 0.0f, 0.0f, 0.0f);
    at->y = MaxR(at->y, 0.0f);
    float dist = c.dist, pitch = c.pitch, yaw = c.yaw, roll = c.roll;
    GameCamera_PlaceAround(o, eye, at, ((Vec3WA *)&o->shotForward), dist, pitch, yaw, roll);
    if (c.offsetX != 0.0f || c.offsetY != 0.0f || c.offsetZ != 0.0f)
        GameCamera_GetUnitPoint(o, c.unit, c.part, at, c.offsetX, c.offsetY, c.offsetZ);
}

extern "C" void GameCamera_StartKeyShot(GameCameraView *view, int kind)
{
    int b = (int)Battle_Get();
    if (!b)
        return;
    Vec3WA t;
    int who;
    BattleCameraKey p;
    if (kind == 0x11)
        p = ((Battle *)b)->camera->keys[0];
    else if (kind == 0x12)
        p = ((Battle *)b)->camera->keys[2];
    else if (kind == 0x13)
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
    BattleUnit_GetForward(a, &t);
    (*(Vec3WA *)&view->shotForward) = t;
    Calc(view, &eye, &at, p);
    view->eye = eye;
    view->target = at;
    GameCamera_SetRoll(view, p.cameraRoll);
}
