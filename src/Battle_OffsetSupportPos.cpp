#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/vec_copy.h"
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *); void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *); void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float); void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
void Vec3_RotateY(Pos3W *, float, const Pos3W *);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { const Pos3W *q = &b; Pos3W r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(Pos3W &o, const Pos3W &a, float k) { const Pos3W *q = &a; Pos3W r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Nrm(Pos3W &o, const Pos3W &a) { Pos3W r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void AddEq(Pos3W &a, const Pos3W &b) { Pos3W n; Pos3W *p = &n; Add(n, a, b); a = n; }
inline void Rot(Pos3W &q, const Pos3W &a, float k, Pos3W &n) { Pos3W *w = &q; Nrm(n, a); Vec3_RotateY(w, k, &n); }


inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void Battle_OffsetSupportPos(Battle *battle, Pos3W *dir, Pos3W *pos, bool side, int flag)
{
    float w = 0.4f, f;
    if (!flag) f = -1.0f; else f = -4.7f;
    if (side && At(battle->units, 1)) { if (At(battle->units, 1)->kind == 0x28) { w = 1.0f; f = -1.0f; } }
    else if (!side && At(battle->units, 0)) { if (At(battle->units, 0)->kind == 0x12 || At(battle->units, 0)->kind == 0x14) { if (!flag) f = -1.3f; } }
    if (!flag) {
        Pos3W s, n;
        if (side) { Pos3W s, q, n; Rot(q, *dir, 1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        else { Pos3W s, q, n; Rot(q, *dir, -1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        Nrm(n, *dir); Mul(s, n, f); AddEq(*pos, s);
    } else {
        Pos3W s, n;
        if (side) { Pos3W s, q, n; Rot(q, *dir, 1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        else { Pos3W s, q, n; Rot(q, *dir, -1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        Nrm(n, *dir); Mul(s, n, f); AddEq(*pos, s);
    }
}
