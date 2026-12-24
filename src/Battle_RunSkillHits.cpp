#include "game/battle.h"

extern "C" {
int BattleUnit_TakeSkillHit(BattleUnit *);
void Battle_ApplySkillHit(Battle *, BattleUnit *);

void Battle_RunSkillHits(Battle *battle)
{
    int i = 0;
    int valid = 1;
    BattleUnit **units = battle->units;
    do {
        BattleUnit *unit = (i < 0 || !valid) ? 0 : units[i];
        if (unit && BattleUnit_TakeSkillHit(unit))
            Battle_ApplySkillHit(battle, unit);
        ++i;
        valid = i < 4;
    } while (valid);
}
}
