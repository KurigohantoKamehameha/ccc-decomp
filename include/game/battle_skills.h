#ifndef GAME_BATTLE_SKILLS_H
#define GAME_BATTLE_SKILLS_H

extern "C" {
#include "game/actor.h"
#include "game/funcs.h"
extern void func_08826DDC(Actor *, int);
extern void func_088272C4(Actor *, int);
}

struct EffectGroup {
    unsigned int flags[3];
};

struct Effects { EffectGroup groups[7]; };

struct SkillParams {
    unsigned char f0;
    int id;
    unsigned char f8;
    int fC, f10, f14;
    float f18, f1C, f20, f24, f28, f2C, f30;
    int f34, f38;
};

struct SkillUnit {
    Actor *actor;
    char pad04[0x10];
    int side;
    char pad18[0x58 - 0x18];
    int skill;
    SkillParams params;
    char pad98[0x124 - 0x98];
    unsigned uses;
    char pad128[0x58];
    Effects effects;
    char pad1D4[0x1128 - 0x1D4];
    void *script;
    int *actions, *skills;
    char pad1134[0x12E8 - 0x1134];
    int pending;
};

extern "C" int func_088419E8(SkillUnit *, int);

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
