#include "game/battle.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
struct Unit;
struct Key { int who, part; float f8, fC, f10, f14, f18, f1C, f20, f24; };
struct Shot { Key a, b; int f50, f54; };

struct BattleView : Battle {
    char *Tab() const { return (char *)table; }
};

struct Cam {
    char pad0[0x48]; int f48; char pad4C[0x2E4]; V f330, f340; char pad350[0xB0]; V f400; int f410; char pad414[0x30]; int f444; char pad448[0x48]; V f490, f4A0, f4B0, f4C0; char pad4D0[4]; int f4D4, f4D8;
};
struct CamM : Cam {
    void S4(int v) { f4D8 = v; f48 |= 0x20; }
    void S3(int v) { f4D4 = v; f48 |= 0x20; }
    void Pa(const V &v) { f490 = v; f48 |= 0x20; }
    void Pb(const V &v) { f4A0 = v; f48 |= 0x20; }
    void Pc(const V &v) { f4B0 = v; f48 |= 0x20; }
    void Pd(const V &v) { f4C0 = v; f48 |= 0x20; }
};
struct CamN : CamM { };
extern "C" {
void func_0882E114(CamM *, float);
void func_0882E168(CamM *, int, float);
int func_0882BDB4(BattleUnit *, BattleUnit *);
void func_0884106C(BattleUnit *, V *);
void func_0882FE64(CamM *, int, int, V *, float, float, float);
void func_0882D65C(CamM *, V *, V *, V *, float, float, float, float);
void func_0882FBE0(CamM *, int, int);
void func_0882D30C(CamM *);
}
inline float MaxR(const float &a, const float &b) { return a < b ? b : a; }
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void ClampLo(V *p) { p->y = MaxR(p->y, 0.0f); }
extern "C" void func_08832AA0(CamN *o)
{
    BattleView *b = (BattleView *)Battle_Get();
    if (!b) return;
    V t, eye, at; V *pt = &t; Copy(t, o->f340); eye = t; CamN *c2 = o; t.x = c2->f330.x; t.y = c2->f330.y; t.z = c2->f330.z; at = t;
    if (o->f410 == 0) {
        func_0882E114(o, 0.0f);
        func_0882E168(o, 0, 0.0f);
        BattleUnit **us = b->units;
        int r = func_0882BDB4(us[0], us[1]); Shot sh = *(Shot *)(b->Tab() + r * 0x108 + o->f444 * 0x58 + 0x3C);
        Key k0 = sh.a, k1 = sh.b;
        if (!At(us, k0.who)) return;
        V ea, eb, ta, tb, dir; int un; Key e; int *pun = &un;
        for (int i = 0; i < 2; i++) {
            Key *p = i == 0 ? &k0 : &k1;
            e = *p;
            BattleUnit *u = At(us, e.who);
            if (!u) return;
            V *pa, *pe;
            if (i == 0) { pa = &ea; pe = &eb; } else { pa = &ta; pe = &tb; }
            func_0884106C(u, &dir);
            o->f400 = dir;
            func_0882FE64(o, e.who, e.part, pe, 0.0f, 0.0f, 0.0f);
            ClampLo(pe);
            func_0882D65C(o, pa, pe, &o->f400, e.f10, e.f8, e.fC, e.f14);
            if (e.f18 != 0.0f || e.f1C != 0.0f || e.f20 != 0.0f) func_0882FE64(o, e.who, e.part, pe, e.f18, e.f1C, e.f20);
        }
        eye = ea; at = eb;
        if (sh.f54 > 0) {
            int m = sh.f50 == 0 ? 0 : sh.f50 == 1 ? 1 : 2;
            func_0882FBE0(o, 4, 0);
            o->S4(m); o->S3(sh.f54); o->Pa(eye); o->Pb(at); o->Pc(ta); o->Pd(tb);
            func_0882D30C(o);
        }
        func_0882E114(o, k0.f24);
    }
    o->f340 = eye; o->f330 = at;
    o->f410++;
}
