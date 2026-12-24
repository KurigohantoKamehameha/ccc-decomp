#include "game/battle.h"

extern "C" void Battle_ClearExtraSkillAt(Battle *battle, int p1)
{
    battle->extraSkillFlags = (battle->extraSkillFlags & (~(1 << p1)));
}
