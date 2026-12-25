#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/chara_ids.h"

using namespace vec_ops;

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void AddTo(Pos3W &a, const Pos3W &b)
{
    Pos3W n;
    Pos3W *p = &n;
    Add(n, a, b);
    a = n;
}

inline void Rot(Pos3W &q, const Pos3W &a, float k, Pos3W &n)
{
    Pos3W *w = &q;
    Normalize(n, a);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&n, k);
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_OffsetSupportPos(Battle *battle, Pos3W *dir, Pos3W *pos, bool side, int flag)
{
    float w = 0.4f, f;
    if (!flag)
        f = -1.0f;
    else
        f = -4.7f;
    if (side && At(battle->units, 1)) {
        if (At(battle->units, 1)->kind == CHARA_KIARA) {
            w = 1.0f;
            f = -1.0f;
        }
    } else if (!side && At(battle->units, 0)) {
        if (At(battle->units, 0)->kind == CHARA_ARCHER || At(battle->units, 0)->kind == CHARA_GILGAMESH) {
            if (!flag)
                f = -1.3f;
        }
    }
    if (!flag) {
        Pos3W s, n;
        if (side) {
            Pos3W s, q, n;
            Rot(q, *dir, 1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        } else {
            Pos3W s, q, n;
            Rot(q, *dir, -1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        }
        Normalize(n, *dir);
        Mul(s, n, f);
        AddTo(*pos, s);
    } else {
        Pos3W s, n;
        if (side) {
            Pos3W s, q, n;
            Rot(q, *dir, 1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        } else {
            Pos3W s, q, n;
            Rot(q, *dir, -1.57079637f, n);
            Mul(s, q, w);
            AddTo(*pos, s);
        }
        Normalize(n, *dir);
        Mul(s, n, f);
        AddTo(*pos, s);
    }
}
