#include "game/actor.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

struct Fv {
    float v[3];
};

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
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

inline void Bone(Unit *unit, Mtx &m)
{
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

inline void SubC(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = ((Fv *)&r)->v[0];
    o.y = ((Fv *)&r)->v[1];
    o.z = ((Fv *)&r)->v[2];
}

inline void Get(Pos3W &pos, Unit *unit, Mtx &m)
{
    Bone(unit, m);
    Copy(pos, m.pos);
}

inline Unit *Uls2(Unit **b, int i)
{
    return b[i];
}

void Battle_GetAxis(Battle *battle, Pos3W *dir, Pos3W *mid)
{
    Pos3W sum, half, n;
    Pos3W *ps = &sum;
    Mtx m;
    Pos3W pos, p1;
    Pos3W *w0 = &pos;
    Ls &units = battle->units;
    Unit *foe;
    int z0 = 0, z1 = 1;
    Get(pos, Uls2(battle->units.u, 0), m);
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
        int kind = foe->kind;
        if (kind == 0x70 || kind == 0x71 || kind == 0x72 || kind == 0x73 || kind == 0x74) {
            Pos3W half2, n2;
            Normalize(n2, *dir);
            Mul(half2, n2, 0.6f);
            AddEq(*mid, half2);
        }
    }
}
