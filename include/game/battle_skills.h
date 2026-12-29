#ifndef GAME_BATTLE_SKILLS_H
#define GAME_BATTLE_SKILLS_H

#include "game/bool.h"

extern "C" {
#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/flag_funcs.h"
}

struct Effects { EffectGroup groups[7]; };

static inline bool HasFlag(EffectGroup *group, int word, int bit)
{
    return (group->flags[word] & (1u << bit)) != 0;
}

static inline bool HasEffect(Effects *effects, unsigned flag)
{
    int count = 0;
    int i = 0;
    int word, bit;
    int *bitOut = &bit;
    EffectGroup *group = effects->groups;
    for (; i < 7; ++i, ++group) {
        Flag_Split(flag, &word, bitOut);
        if (HasFlag(group, word, bit)) ++count;
    }
    return count > 0;
}

#endif
