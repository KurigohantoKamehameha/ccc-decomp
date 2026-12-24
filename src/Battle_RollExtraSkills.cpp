#include "game/rng.h"

namespace {

}

#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_RollExtraSkills(Battle *battle, int threshold)
{
    battle->extraSkillFlags = 0;
    Rng random;
    int i = 0;
    do {
        int roll = random.Next() % 100;
        if (i && roll <= threshold)
            battle->extraSkillFlags |= 1 << i;
        ++i;
    } while (i < 6);
}
