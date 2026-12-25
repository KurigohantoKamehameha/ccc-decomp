#include "game/battle_unit.h"
#include "game/vec_ops.h"
#include "game/battle_unit_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void HalfD(Vec3WA &o, const Vec3WA &a, int m)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    float k = (float)(m / 2);
    Vfpu_Vec3Scale(&r, q, 1.0f / k);
    Copy(o, r);
}

inline void Half(Vec3WA &o, const Vec3WA &a, int m)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    m /= 2;
    Vfpu_Vec3Scale(&r, q, (float)m);
    Copy(o, r);
}

inline void Rot(Vec3WA &q, const Vec3WA &a, const Vec3WA &b, float k, Vec3WA &n)
{
    Vec3WA *w = &q;
    Sub(n, a, b);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&n, k);
}

int BattleUnit_StepMove(BattleUnit *unit, int mode, int n)
{
    Vec3WA p, a, b, c, d, e, q;
    Vec3WA *pp = &p, *pe = &e;
    if (n < unit->moveTime)
        return 1;
    switch (mode) {
    case 0:
        Sub(c, unit->moveTarget, unit->moveStart);
        Mul(b, c, (float)unit->moveTime);
        Mul(a, b, 1.0f / (float)n);
        Add(p, unit->moveStart, a);
        unit->position = p;
        break;
    case 1:
        Sub(a, unit->moveTarget, unit->moveStart);
        Half(b, a, (n + n - unit->moveTime + 1) * unit->moveTime);
        HalfD(c, b, (n + 1) * n);
        Add(p, unit->moveStart, c);
        unit->position = p;
        break;
    case 2:
        Sub(a, unit->moveTarget, unit->moveStart);
        Half(b, a, (unit->moveTime - 1) * unit->moveTime);
        HalfD(c, b, (n - 1) * n);
        Add(p, unit->moveStart, c);
        unit->position = p;
        break;
    case 3:
    case 4:
        float k = 20.0f / (float)n * 0.01745329252f;
        if (mode == 3)
            k = -k;
        Rot(q, unit->position, unit->moveTarget, k, d);
        Add(e, q, unit->moveTarget);
        unit->position = e;
        break;
    }
    int t = unit->moveTime;
    int r = t >= n;
    unit->moveTime = t + 1;
    return r;
}
