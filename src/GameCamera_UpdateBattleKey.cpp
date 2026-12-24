#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
struct GameCameraView : GameCamera {
    void PutAt(Vec3WA *r) const { r->x = target.x; r->y = target.y; r->z = target.z; }
};







inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline BattleUnit *Pick(BattleUnit **l, int i) { if (i < 0 || i >= 4) return 0; return l[i]; }
struct UnitList { BattleUnit *list[4]; BattleUnit *Get(int i) { return Pick(list, i); } };


extern "C" {
void BattleUnit_GetForward(BattleUnit *, Vec3WA *);
void GameCamera_GetUnitPoint(GameCameraView *, int, int, Vec3WA *, float, float, float);
void GameCamera_PlaceAround(GameCameraView *, Vec3WA *, Vec3WA *, Vec3WA *, float, float, float, float);
void Vec3_RotateAxis(Vec3WA *, const Vec3WA *, const Vec3WA *, float);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
}
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec3WA r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { const Vec3WA *q = &a; Vec3WA r; Vfpu_Vec3Normalize(&r, q); Copy(o, r); }
inline float Len(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline float MaxR(const float &v, const float &lo) { return v < lo ? lo : v; }
inline void Calc(GameCameraView *o, Vec3WA *eye, Vec3WA *at, const BattleCameraKey &c)
{
    GameCamera_GetUnitPoint(o, c.unit, c.part, at, 0.0f, 0.0f, 0.0f);
    at->y = MaxR(at->y, 0.0f);
    float dist = c.dist, pitch = c.pitch, yaw = c.yaw, roll = c.roll;
    GameCamera_PlaceAround(o, eye, at, ((Vec3WA *)&o->shotForward), dist, pitch, yaw, roll);
    if (c.offsetX != 0.0f || c.offsetY != 0.0f || c.offsetZ != 0.0f)
        GameCamera_GetUnitPoint(o, c.unit, c.part, at, c.offsetX, c.offsetY, c.offsetZ);
}
extern "C" void GameCamera_UpdateBattleKey(GameCameraView *view)
{
    int b = (int)Battle_Get();
    if (!b)
        return;
    Vec3WA t;
    Vec3WA unused;
    Vec3WA eye, at;
    BattleCameraKey p;
    Vec3WA n, n2, n3;
    Vec3WA up, dir, rot;
    Vec3WA *pu = &unused;
    Copy(t, view->eye);
    eye = t;
    view->PutAt(&t);
    at = t;
    p = ((Battle *)b)->camera->battleKey;
    int who = p.unit;
    BattleUnit *a = ((UnitList *)((Battle *)b)->units)->Get(who);
    if (!a) return;
    BattleUnit_GetForward(a, &t);
    (*(Vec3WA *)&view->shotForward) = t;
    Calc(view, &eye, &at, p);
    Vec3WA *pw = &up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Vec3WA *pd = &dir;
    Sub(n, eye, at);
    Nrm(dir, n);
    Sub(n2, eye, at);
    Vec3WA *pn2 = &n2;
    float len = Len(n2);
    Vec3_RotateAxis(&rot, &dir, &up, p.cameraRoll * view->shotFrame * 0.017453292f);
    Mul(n2, rot, len);
    Vec3WA *p3 = &n3;
    Add(n3, at, n2);
    eye = n3;
    view->eye = eye;
    view->target = at;
    view->shotFrame += 1;
}
