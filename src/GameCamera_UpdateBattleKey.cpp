#include "game/battle.h"
#include "game/battle_camera.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline BattleUnit *Pick(BattleUnit **l, int i) { if (i < 0 || i >= 4) return 0; return l[i]; }
struct UnitList { BattleUnit *list[4]; BattleUnit *Get(int i) { return Pick(list, i); } };

struct Cam { char p00[0x330]; V f330, f340; char p350[0xB0]; V f400; int f410;
    void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } };
extern "C" {
void BattleUnit_GetForward(BattleUnit *, V *);
void GameCamera_GetUnitPoint(Cam *, int, int, V *, float, float, float);
void GameCamera_PlaceAround(Cam *, V *, V *, V *, float, float, float, float);
void Vec3_RotateAxis(V *, const V *, const V *, float);
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
void Vfpu_Vec3Normalize(V *, const V *);
float Vfpu_Sqrtf(float);
}
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { const V *q = &a; V r; Vfpu_Vec3Normalize(&r, q); Copy(o, r); }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline float MaxR(const float &v, const float &lo) { return v < lo ? lo : v; }
inline void Calc(Cam *o, V *eye, V *at, const BattleCameraKey &c)
{
    GameCamera_GetUnitPoint(o, c.unit, c.part, at, 0.0f, 0.0f, 0.0f);
    at->y = MaxR(at->y, 0.0f);
    float dist = c.f10, pitch = c.f8, yaw = c.fC, roll = c.f14;
    GameCamera_PlaceAround(o, eye, at, &o->f400, dist, pitch, yaw, roll);
    if (c.f18 != 0.0f || c.f1C != 0.0f || c.f20 != 0.0f)
        GameCamera_GetUnitPoint(o, c.unit, c.part, at, c.f18, c.f1C, c.f20);
}
extern "C" void GameCamera_UpdateBattleKey(Cam *o)
{
    int b = (int)Battle_Get();
    if (!b)
        return;
    V t;
    V unused;
    V eye, at;
    BattleCameraKey p;
    V n, n2, n3;
    V up, dir, rot;
    V *pu = &unused;
    Copy(t, o->f340);
    eye = t;
    o->PutAt(&t);
    at = t;
    p = ((Battle *)b)->camera->f784;
    int who = p.unit;
    BattleUnit *a = ((UnitList *)((Battle *)b)->units)->Get(who);
    if (!a) return;
    BattleUnit_GetForward(a, &t);
    o->f400 = t;
    Calc(o, &eye, &at, p);
    V *pw = &up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    V *pd = &dir;
    Sub(n, eye, at);
    Nrm(dir, n);
    Sub(n2, eye, at);
    V *pn2 = &n2;
    float len = Len(n2);
    Vec3_RotateAxis(&rot, &dir, &up, p.f24 * o->f410 * 0.017453292f);
    Mul(n2, rot, len);
    V *p3 = &n3;
    Add(n3, at, n2);
    eye = n3;
    o->f340 = eye;
    o->f330 = at;
    o->f410 += 1;
}
