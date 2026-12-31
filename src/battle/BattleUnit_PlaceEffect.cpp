#include "game/addr.h"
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
Mi BattleUnit_GetEffectMatrix(BattleUnit *, int, Addr);
}

inline void ScaleMatrix(Mi &matrix, Vec4A &scale)
{
    Mat scaling;
    Vfpu_Mat4Identity(&scaling);
    scaling.a.x = scale.x;
    scaling.b.y = scale.y;
    scaling.c.z = scale.z;
    Vfpu_Mat4Mul(&matrix, &matrix, &scaling);
}

inline int PlayCommonSe(int id)
{
    int a = 0;
    return Sound_PlaySeIndex(g_Sound, id, a, 0, 0x7F, 0x40);
}

inline void SetPos(Effect *effect, const Vec3 &position)
{
    if (effect)
        effect->position = position;
}

inline void SetAngles(Effect *effect, const Vec3 &rotation)
{
    if (effect)
        effect->rotation = rotation;
}

int BattleUnit_PlaceEffect(BattleUnit *unit, Effect *effect, int bone, int sound, int mask)
{
    int channel = -1;
    if (bone == 0x21)
        return PlayCommonSe(sound);
    bool usesMatrix = false, usesPosition = false;
    switch (bone) {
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
        usesMatrix = true;
        break;
    default:
        usesPosition = true;
        break;
    }
    if (usesMatrix) {
        Mi effectMatrix = BattleUnit_GetEffectMatrix(unit, bone, 0);
        Vec4A pos = effectMatrix.d;
        Vec4A scale;
        Vec4A *scalePtr = &scale;
        scale.x = 100.0f;
        scale.y = 100.0f;
        scale.z = 100.0f;
        scale.w = 100.0f;
        ScaleMatrix(effectMatrix, scale);
        effectMatrix.d = pos;
        Mi placed = effectMatrix;
        if (effect)
            Effect_SetMatrix(effect, &placed);
    } else if (usesPosition) {
        Pos3W rot, pos;
        Pos3W *posPtr = &pos, *rotPtr = &rot;
        BattleUnit_GetBonePos(unit, (Vec3 *)posPtr, bone, rotPtr);
        if (unit->kind == 0x16 && unit->state == 0x1F && unit->frame == 0) {
            Pos3W turn;
            Pos3W *turnPtr = &turn;
            turn.x = 0.0f;
            turn.y = 0.0f;
            turn.z = 0.0f;
            rot = turn;
        } else if (unit->kind == CHARA_SABER && unit->frame == 0) {
            if (unit->state == 0x1F) {
                Pos3W turn;
                Pos3W *turnPtr = &turn;
                turn.x = 0.0f;
                turn.y = 0.0f;
                turn.z = 0.0f;
                rot = turn;
            } else if (unit->state == 0x18 || unit->state == 0x19 || unit->state == 0x1A) {
                if (!Battle_Get()) {
                    Pos3W turn;
                    Pos3W *turnPtr = &turn;
                    turn.x = 0.0f;
                    turn.y = 0.0f;
                    turn.z = 0.0f;
                    rot = turn;
                } else if (unit->side == 0 || unit->side == 2) {
                    Pos3W turn;
                    Pos3W *turnPtr = &turn;
                    turn.x = 0.0f;
                    turn.y = 1.5708f;
                    turn.z = 0.0f;
                    rot = turn;
                }
            }
        }
        Vec3 place = *(Vec3 *)posPtr;
        SetPos(effect, place);
        Vec3 angles = *(Vec3 *)rotPtr;
        SetAngles(effect, angles);
    }
    int soundBits = mask;
    soundBits &= sound;
    if (soundBits != -1 && sound != -1)
        channel = PlayCommonSe(sound);
    return channel;
}
