#ifndef GAME_SKILL_SET_H
#define GAME_SKILL_SET_H

#include "game/save.h"

extern "C" int func_08823EF8(int);
extern "C" int func_0882546C(int, int, int, int, unsigned char);

static inline bool UsesSkillSet(int character)
{
    if (character == 17 || character == 18 || character == 19 ||
        character == 20 || character == 38) return true;
    return false;
}

#endif
