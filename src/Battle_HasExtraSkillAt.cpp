#include "game/battle.h"
extern "C" int Battle_HasExtraSkillAt(Battle *battle, int n)
{
    int k = Battle_UnitAt(battle->units, 1)->kind;
    int r = 0;
    if (n > 0 && k == 0x29) {
        BattleUnit *u = Battle_UnitAt(battle->units, 0);
        if (u && (unsigned char)((*(unsigned int *)((char *)u + 0x140) & 0x40) != 0) && (battle->extraSkillFlags & (1 << n)))
            r = 1;
    }
    return r;
}
