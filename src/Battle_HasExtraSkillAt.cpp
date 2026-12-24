#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_HasExtraSkillAt(Battle *battle, int n)
{
    int k = Battle_UnitAt(battle->units, 1)->kind;
    int r = 0;
    if (n > 0 && k == 0x29) {
        BattleUnit *u = Battle_UnitAt(battle->units, 0);
        if (u && (unsigned char)((u->ailmentFlags & 0x40) != 0) && (battle->extraSkillFlags & (1 << n)))
            r = 1;
    }
    return r;
}
