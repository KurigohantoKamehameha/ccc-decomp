#include "game/battle.h"
#include "game/battle_camera.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline BattleUnit *Pick(BattleUnit **l, int i) { if (i < 0 || i >= 4) return 0; return l[i]; }
struct UnitList { BattleUnit *list[4]; BattleUnit *Get(const int &i) { return Pick(list, i); } };

struct Cam { char p00[0x330]; V f330, f340; char p350[0xB0]; V f400; int f410;
    void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } };
extern "C" {
void func_0884106C(BattleUnit *, V *);
void func_0882FE64(Cam *, int, int, V *, float, float, float);
void func_0882D65C(Cam *, V *, V *, V *, float, float, float, float);
void func_0882E114(Cam *, float);
void func_0882FBE0(Cam *, int, int);
}
inline float MaxR(const float &v, const float &lo) { return v < lo ? lo : v; }
inline void Calc(Cam *o, V *eye, V *at, const BattleCameraKey &c)
{
    func_0882FE64(o, c.unit, c.part, at, 0.0f, 0.0f, 0.0f);
    at->y = MaxR(at->y, 0.0f);
    float dist = c.f10, pitch = c.f8, yaw = c.fC, roll = c.f14;
    func_0882D65C(o, eye, at, &o->f400, dist, pitch, yaw, roll);
    if (c.f18 != 0.0f || c.f1C != 0.0f || c.f20 != 0.0f)
        func_0882FE64(o, c.unit, c.part, at, c.f18, c.f1C, c.f20);
}
extern "C" void func_0882D8BC(Cam *o, int kind)
{
    int b = (int)Battle_Get();
    if (!b)
        return;
    V t;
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
    V eye, at;
    who = p.unit;
    func_0882FBE0(o, 5, 0);
    BattleUnit *a = ((UnitList *)((Battle *)b)->units)->Get(who);
    if (!a)
        return;
    Copy(t, o->f340);
    eye = t;
    o->PutAt(&t);
    at = t;
    func_0884106C(a, &t);
    o->f400 = t;
    Calc(o, &eye, &at, p);
    o->f340 = eye;
    o->f330 = at;
    func_0882E114(o, p.f24);
}
