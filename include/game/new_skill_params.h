#ifndef GAME_NEW_SKILL_PARAMS_H
#define GAME_NEW_SKILL_PARAMS_H

#include "game/battle_unit.h"

// SkillParams as the skill code creates them; the unit keeps the plain struct.
struct NewSkillParams : SkillParams {
    NewSkillParams()
    {
        preview = 0;
        id = -1;
        crit = 0;
        mp = 0;
        hp = 0;
        reduction = 0;
        magicDefenseMod = 0.0f;
        magicAttackMod = 0.0f;
        targetCritMod = 0.0f;
        critMod = 0.0f;
        defenseMod = 0.0f;
        attackMod = 0.0f;
        startHp = 0;
        damageCut = 0;
        multiplier = -1.0f;
    }
};

#endif
