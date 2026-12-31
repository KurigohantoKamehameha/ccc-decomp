#ifndef GAME_HIT_EFFECT_PARAMS_H
#define GAME_HIT_EFFECT_PARAMS_H

#include "game/ref.h"
#include "game/vec_copy.h"

struct BattleUnit;

struct UnitHit {
    int damage;
    int action;
    REF(BattleUnit) source;
    int sound;
    int bone;
    int effect;
    int cmdKind;
    int extra;
};

struct HitEffectParams {
    int frame;
    REF(BattleUnit) source;
    int sound, bone, effect, addsEffect, action;
    Pos3W position;
    unsigned char applies, mode;

    HitEffectParams()
    {
        action = -1;
        addsEffect = -1;
        effect = -1;
        bone = -1;
        frame = -1;
        source = 0;
        position = Pos3W(0.0f, 0.0f, 0.0f);
        applies = 1;
        mode = 0;
        sound = 100;
    }
};

#endif
