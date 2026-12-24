extern "C" {
#include "game/battle.h"
int Chara_CountSkills(int);

int Battle_CountUnitSkills(int index)
{
    Battle *battle = Battle_Get();
    int result = 0;
    if (battle) {
        int has = Battle_UnitAt(battle->units, index) != 0;
        if (has) {
            BattleUnit *unit = Battle_UnitAt(battle->units, index);
            result = Chara_CountSkills((int)unit->actor);
        }
    }
    return result;
}
}
