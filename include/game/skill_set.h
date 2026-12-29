#ifndef GAME_SKILL_SET_H
#define GAME_SKILL_SET_H

#include "game/bool.h"
#include "game/save.h"

static inline bool UsesSkillSet(int character)
{
    if (character == 17 || character == 18 || character == 19 ||
        character == 20 || character == 38) return true;
    return false;
}

#endif
