#include "game/actor.h"
#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *);
void Vfpu_Vec3Add(Vec3A *, const Vec3A *, const Vec3A *);
void Vfpu_Vec3Scale(Vec3A *, const Vec3A *, float);
void Vfpu_Vec3Normalize(Vec3A *, const Vec3A *);
float Vfpu_Sqrtf(float);
}
inline void Copy(Vec3A &o, const Vec3A &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Vec3A &o, const Vec3A &a, const Vec3A &b) { Vec3A r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3A &o, const Vec3A &a, float k) { Vec3A r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3A &o, const Vec3A &a) { const Vec3A *q = &a; Vec3A r; Vfpu_Vec3Normalize(&r, q); Copy(o, r); }
struct Param { int who, kind; float f8, fC, f10, f14, f18, f1C, f20, f24; };

struct BattleUnitView : BattleUnit {
    void Put(Vec3A *r) const { r->x = position.x; r->y = position.y; r->z = position.z; }
};

struct Pair { Param s[2]; int mode, frames; };
struct Table { char p00[0x7AC]; Pair a, b; };
inline BattleUnitView *Pick(BattleUnitView **l, int i) { if (i < 0 || i >= 4) return 0; return l[i]; }
struct UnitList { BattleUnit *list[4]; BattleUnit *Get(int i) { return Pick((BattleUnitView **)list, i); } };

struct Cam { char p00[0x48]; int f48; char p4C[0x2E4]; Vec3A f330, f340; char p350[0xB0]; Vec3A f400; int f410; char p414[0x7C]; Vec3A f490, f4A0, f4B0, f4C0; int f4D0, f4D4, f4D8; 
void PutAt(Vec3A *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } };
extern "C" {
void BattleUnit_GetForward(BattleUnitView *, Vec3A *);
}
struct IMat { int m[16]; };
struct Rows { float m[12]; float px, py, pz, pw; } __attribute__((aligned(16)));
union Mat { IMat i; Rows r; };
extern "C" { extern IMat g_IdentityMatrix; int Chara_GetKind(Actor *); void Model_GetWorldMatrixById(ActorModel *, int, Mat *); void Battle_GetAxis(Battle *, Vec3A *, Vec3A *); void Vec3_RotateY(Vec3A *, const Vec3A *, float); }
inline void operator+=(Vec3A &a, const Vec3A &b) { Vec3A n; Vec3A *p = &n; Add(n, a, b); a = n; }
inline void SetV(Vec3A &o, Vec3A &t, float x, float y, float z) { t.x = x; t.y = y; t.z = z; o = t; }
extern "C" void GameCamera_GetUnitPoint(Cam *o, int who, int kind, Vec3A *out, float x, float y, float z)
{
    Battle *mb = Battle_Get();
    if (!mb)
        return;
    BattleUnitView *a = (BattleUnitView *)((UnitList *)mb->units)->Get(who);
    if (!a)
        return;
    Vec3A dir, n;
    Mat m;
    Vec3A t, s;
    Vec3A bside;
    BattleUnit_GetForward(a, &dir);
    Nrm(n, dir);
    m.i = g_IdentityMatrix;
    Vec3A *pn = &n;
    out->x = out->y = out->z = 0.0f;
    Vec3A *pt;     switch (kind)
    {
    case 0:
        { pt = &t;         a->Put(&t); *out = t;
        } break;
    case 1:
        { pt = &t;         if (Chara_GetKind(a->actor) != 2)
            Model_GetWorldMatrixById(&a->actor->resource, 4, &m);
        else
            Model_GetWorldMatrixById(&a->actor->resource, 0x385, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        if (a->kind == 0x57 || a->kind == 0x58 || a->kind == 0x59 || a->kind == 0x5A || a->kind == 0x5B)
            out->y += 1.0f;
        if (a->kind == 0x7F || a->kind == 0x80 || a->kind == 0x81 || a->kind == 0x82 || a->kind == 0x83)
            out->y += 0.5f;
        } break;
    case 2:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 3:
        { pt = &t;         {
            Battle_GetAxis(mb, pt, out); n = t;
        }
        } break;
    case 4:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xcd, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 5:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xce, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 6:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xcf, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 7:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xd0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 8:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xd1, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 9:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xd2, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 10:
        { pt = &t;         Model_GetWorldMatrixById(&a->actor->resource, 0xd3, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        } break;
    case 11:
        { pt = &t;         if (Chara_GetKind(a->actor) != 2)
            Model_GetWorldMatrixById(&a->actor->resource, 4, &m);
        else
            Model_GetWorldMatrixById(&a->actor->resource, 0x385, &m);
        SetV(*out, t, m.r.px, m.r.py, 0.0f);
        } break;
    }
    if (x == 0.0f && y == 0.0f && z == 0.0f)
        return;
    Vec3A *pb = &bside;
    Vec3_RotateY(pb, pn, -1.5707964f);
    Mul(s, *pb, x);
    Vec3A *ps = &s;
    *out += *ps;
    out->y += y;
    Mul(s, *pn, z);
    *out += *ps;
}
