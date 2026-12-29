#include "game/actor.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

struct Fv {
    float v[3];
};

inline float LenV(const Pos3W &d)
{
    float x = d.x, y = d.y, z = d.z;
    return Vfpu_Sqrtf(x * x + y * y + z * z);
}

inline void Zr(Pos3W &v)
{
    v.x = v.y = v.z = 0.0f;
}

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void Div(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *result = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, result, 1.0f / k);
    Copy(o, r);
}

inline void AddEq(Pos3W &a, const Pos3W &b)
{
    Pos3W n;
    Pos3W *position = &n;
    Add(n, a, b);
    a = n;
}
struct Unit;

struct __attribute__((aligned(16))) Mtx {
    float m[3][4];
    Pos3W pos;
    void Bn(Unit *u);

    void Get(Pos3W *o) const
    {
        o->x = pos.x;
        o->y = pos.y;
        o->z = pos.z;
    }
};

struct Mtx;

struct Unit {
    Actor *actor;
    char p[0x14];
    int kind;
};

struct Ls {
    Unit *u[4];

    Unit *Raw(int i) const { return u[i]; }

    Unit *&operator[](int i) { return u[i]; }

    const Unit *Cr(int i) const { return u[i]; }
};

struct Battle {
    char p[0xF4];
    Ls units;
};

inline void MulH(Pos3W &o, const Pos3W &a, float k)
{
    float j = k * 0.5f;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, j);
    Copy(o, r);
}

inline void Set3(Pos3W &o, Pos3W p)
{
    o.x = p.x;
    o.y = p.y;
    o.z = p.z;
}

inline float Sq(float x)
{
    return x * x;
}

inline void SubP(Pos3W *out, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

inline float LenA(const Pos3W *vector)
{
    float x = vector->x, y = vector->y, z = vector->z;
    return Vfpu_Sqrtf(x * x + y * y + z * z);
}

inline float LenB(const Pos3W &v)
{
    float s = v.x * v.x;
    s += v.y * v.y;
    s += v.z * v.z;
    return Vfpu_Sqrtf(s);
}

inline float Len2(float x, float y, float z)
{
    return Vfpu_Sqrtf(x * x + y * y + z * z);
}

inline void Bone(Unit *unit, Mtx &m)
{
    if (!unit) {
        m.pos.x = m.pos.y = m.pos.z = 0.0f;
    } else
        Model_GetWorldMatrixById(&unit->actor->model, 0, &m);
}

inline void Bn2(Unit *unit, Mtx *matrix)
{
    if (!unit) {
        matrix->pos.x = matrix->pos.y = matrix->pos.z = 0.0f;
    } else
        Model_GetWorldMatrixById(&unit->actor->model, 0, matrix);
}

inline Unit *At(Unit **u, int i)
{
    return u[i];
}

inline void Gb(Unit **us, int i, Mtx &m)
{
    Unit *unit = us[i];
    if (!unit) {
        m.pos.x = m.pos.y = m.pos.z = 0.0f;
    } else
        Model_GetWorldMatrixById(&unit->actor->model, 0, &m);
}

inline void Mtx::Bn(Unit *unit)
{
    if (!unit) {
        pos.x = pos.y = pos.z = 0.0f;
    } else
        Model_GetWorldMatrixById(&unit->actor->model, 0, this);
}

inline bool Kd(Unit *unit)
{
    int k = unit->kind;
    if (k == 0x70 || k == 0x71 || k == 0x72 || k == 0x73 || k == 0x74)
        return true;
    return false;
}

inline Pos3W &Bo(Unit *unit, Mtx &m)
{
    Bone(unit, m);
    return m.pos;
}

inline Pos3W SubV(const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    return r;
}

inline void SubC(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = ((Fv *)&r)->v[0];
    o.y = ((Fv *)&r)->v[1];
    o.z = ((Fv *)&r)->v[2];
}

inline float LenC(const Pos3W &d)
{
    float x = d.x * d.x, y = d.y * d.y, z = d.z * d.z;
    return Vfpu_Sqrtf(x + y + z);
}

inline void Get(Pos3W &o, Unit *unit, Mtx &m)
{
    Bone(unit, m);
    Copy(o, m.pos);
}

inline void GetB(Pos3W &o, Battle *battle, int i, Mtx &m)
{
    Unit *unit = battle->units.u[i];
    Bone(unit, m);
    Copy(o, m.pos);
}

inline void GetL(Pos3W &o, Ls &b, int i, Mtx &m)
{
    Unit *unit = b.u[i];
    Bone(unit, m);
    Copy(o, m.pos);
}

inline void GetU(Pos3W &o, Unit **b, int i, Mtx &m)
{
    Unit *unit = b[i];
    Bone(unit, m);
    Copy(o, m.pos);
}

inline Unit *Ubp(Battle *battle, int i)
{
    return battle->units.u[i];
}

inline Unit *Uls(Ls *units, int i)
{
    return units->u[i];
}

inline Unit *Uls2(Unit **b, int i)
{
    return b[i];
}

inline Unit *Uck(Unit **b, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return b[i];
}

void Battle_GetAxis(Battle *battle, Pos3W *dir, Pos3W *mid)
{
    Pos3W sum, half, n;
    Pos3W *ps = &sum;
    Mtx m;
    Pos3W p0, p1;
    Pos3W *w0 = &p0;
    Ls &us = battle->units;
    Unit *foe;
    int z0 = 0, z1 = 1;
    Get(p0, Uls2(battle->units.u, 0), m);
    foe = Uls2(battle->units.u, 1);
    Get(p1, foe, m);
    Pos3W *w1 = &p1;
    SubC(*dir, *w0, *w1);
    float len = Length(*dir);
    Normalize(n, *dir);
    MulH(half, n, len);
    Add(sum, *w1, half);
    *mid = sum;
    if (foe) {
        int k = foe->kind;
        if (k == 0x70 || k == 0x71 || k == 0x72 || k == 0x73 || k == 0x74) {
            Pos3W half2, n2;
            Normalize(n2, *dir);
            Mul(half2, n2, 0.6f);
            AddEq(*mid, half2);
        }
    }
}
