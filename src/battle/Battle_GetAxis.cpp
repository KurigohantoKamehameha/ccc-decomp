#include "game/ref.h"
#include "game/actor.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

struct Fv {
    float v[3];
};

inline void ScaleTo(Pos3W &out, const Pos3W &vec, float factor)
{
    const Pos3W *source = &vec;
    Pos3W scaled;
    Vfpu_Vec3Scale(&scaled, source, factor);
    Copy(out, scaled);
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
    inline void Bn(Unit *u);

    void ReadBonePos(Pos3W *o) const
    {
        o->x = pos.x;
        o->y = pos.y;
        o->z = pos.z;
    }
};

struct Mtx;

struct Unit {
    REF(Actor) actor;
    char p[0x14];
    int kind;
};

struct Ls {
    REF(Unit) u[4];

    Unit *Raw(int i) const { return u[i]; }

    REF(Unit) &operator[](int i) { return u[i]; }

    const Unit *Cr(int i) const { return u[i]; }
};

struct Battle {
    char p[0xF4];
    Ls units;
};

inline void ScaleByHalf(Pos3W &out, const Pos3W &vec, float factor)
{
    float half = factor * 0.5f;
    Pos3W scaled;
    Vfpu_Vec3Scale(&scaled, &vec, half);
    Copy(out, scaled);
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

inline void SubTo(Pos3W &out, const Pos3W &a, const Pos3W &b)
{
    Pos3W diff;
    Vfpu_Vec3Sub(&diff, &a, &b);
    out.x = ((Fv *)&diff)->v[0];
    out.y = ((Fv *)&diff)->v[1];
    out.z = ((Fv *)&diff)->v[2];
}

inline void ReadBonePos(Pos3W &pos, Unit *unit, Mtx &matrix)
{
    Bone(unit, matrix);
    Copy(pos, matrix.pos);
}

inline Unit *UnitAt(REF(Unit) * units, int index)
{
    return units[index];
}

void Battle_GetAxis(Battle *battle, Pos3W *dir, Pos3W *mid)
{
    Pos3W sum, half, direction;
    Pos3W *sumPtr = &sum;
    Mtx matrix;
    Pos3W pos, foePos;
    Pos3W *posPtr = &pos;
    Ls &units = battle->units;
    Unit *foe;
    int unused0 = 0, unused1 = 1;
    ReadBonePos(pos, UnitAt(battle->units.u, 0), matrix);
    foe = UnitAt(battle->units.u, 1);
    ReadBonePos(foePos, foe, matrix);
    Pos3W *foePosPtr = &foePos;
    SubTo(*dir, *posPtr, *foePosPtr);
    float distance = Length(*dir);
    Normalize(direction, *dir);
    ScaleByHalf(half, direction, distance);
    Add(sum, *foePosPtr, half);
    *mid = sum;
    if (foe) {
        int kind = foe->kind;
        if (kind == 0x70 || kind == 0x71 || kind == 0x72 || kind == 0x73 || kind == 0x74) {
            Pos3W half2, direction2;
            Normalize(direction2, *dir);
            ScaleTo(half2, direction2, 0.6f);
            AddEq(*mid, half2);
        }
    }
}
