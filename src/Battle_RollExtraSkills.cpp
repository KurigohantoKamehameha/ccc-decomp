extern "C" int rand(void);

namespace {

struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

}

#include "game/battle.h"

extern "C" void Battle_RollExtraSkills(Battle *battle, int threshold)
{
    battle->extraSkillFlags = 0;
    Random random;
    int i = 0;
    do {
        int roll = random.Next() % 100;
        if (i && roll <= threshold) battle->extraSkillFlags |= 1 << i;
        ++i;
    } while (i < 6);
}
