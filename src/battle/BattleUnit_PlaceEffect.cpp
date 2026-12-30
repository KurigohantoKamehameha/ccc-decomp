#include "game/effect.h"
#include "game/battle.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/sound_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"

struct __attribute__((aligned(16))) Mat {
    Vec4A a, b, c, d;
};

typedef Mat Mi;

extern "C" {
Mi BattleUnit_GetEffectMatrix(BattleUnit *, int, int);
}

inline void Sc(Mi &m, Vec4A &s)
{
    Mat r;
    Vfpu_Mat4Identity(&r);
    r.a.x = s.x;
    r.b.y = s.y;
    r.c.z = s.z;
    Vfpu_Mat4Mul(&m, &m, &r);
}

inline int Se(int id)
{
    int a = 0;
    return Sound_PlaySeIndex(g_Sound, id, a, 0, 0x7F, 0x40);
}

inline void SetPos(Effect *effect, const Vec3 &position)
{
    if (effect)
        effect->position = position;
}

inline void Ang(Effect *effect, const Vec3 &rotation)
{
    if (effect)
        effect->rotation = rotation;
}

int BattleUnit_PlaceEffect(BattleUnit *unit, Effect *battleObject, int st, int snd, int mask)
{
    int ret = -1;
    if (st == 0x21)
        return Se(snd);
    bool m = false, p = false;
    switch (st) {
    case 2:
    case 3:
    case 5:
    case 6:
    case 9:
    case 10:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
        m = true;
        break;
    default:
        p = true;
        break;
    }
    if (m) {
        Mi effectMatrix = BattleUnit_GetEffectMatrix(unit, st, 0);
        Vec4A pos = effectMatrix.d;
        Vec4A sc;
        Vec4A *ps = &sc;
        sc.x = 100.0f;
        sc.y = 100.0f;
        sc.z = 100.0f;
        sc.w = 100.0f;
        Sc(effectMatrix, sc);
        effectMatrix.d = pos;
        Mi c = effectMatrix;
        if (battleObject)
            Effect_SetMatrix(battleObject, &c);
    } else if (p) {
        Pos3W rot, pos;
        Pos3W *pp = &pos, *pr = &rot;
        BattleUnit_GetBonePos(unit, (Vec3 *)pp, st, pr);
        if (unit->kind == 0x16 && unit->state == 0x1F && unit->frame == 0) {
            Pos3W z;
            Pos3W *pz = &z;
            z.x = 0.0f;
            z.y = 0.0f;
            z.z = 0.0f;
            rot = z;
        } else if (unit->kind == CHARA_SABER && unit->frame == 0) {
            if (unit->state == 0x1F) {
                Pos3W z;
                Pos3W *pz = &z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                rot = z;
            } else if (unit->state == 0x18 || unit->state == 0x19 || unit->state == 0x1A) {
                if (!Battle_Get()) {
                    Pos3W z;
                    Pos3W *pz = &z;
                    z.x = 0.0f;
                    z.y = 0.0f;
                    z.z = 0.0f;
                    rot = z;
                } else if (unit->side == 0 || unit->side == 2) {
                    Pos3W z;
                    Pos3W *pz = &z;
                    z.x = 0.0f;
                    z.y = 1.5708f;
                    z.z = 0.0f;
                    rot = z;
                }
            }
        }
        Vec3 a = *(Vec3 *)pp;
        SetPos(battleObject, a);
        Vec3 b = *(Vec3 *)pr;
        Ang(battleObject, b);
    }
    int v = mask;
    v &= snd;
    if (v != -1 && snd != -1)
        ret = Se(snd);
    return ret;
}
