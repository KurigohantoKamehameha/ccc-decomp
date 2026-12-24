#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_ClearExtraSkillAt(Battle *battle, int p1)
{
    battle->extraSkillFlags = (battle->extraSkillFlags & (~(1 << p1)));
}
