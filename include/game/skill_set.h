#ifndef GAME_SKILL_SET_H
#define GAME_SKILL_SET_H

#include "game/save.h"

extern "C" int CharaParam_FindIndex(int);
extern "C" int ServantSkill_Get(int, int, int, int, unsigned char);

static inline bool UsesSkillSet(int character)
{
    if (character == 17 || character == 18 || character == 19 ||
        character == 20 || character == 38) return true;
    return false;
}

#endif
