extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
}

bool Battle_IsSkillClashFor(int actor, int side)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return false;
    }

    int action = Battle_CurAction(battle);
    if (side == 0) {
        if (action == 9 || action == 10) {
            if ((action == 9 && actor == 0) || (action == 10 && actor == 1)) {
                return true;
            }
        }
    } else if (side == 1) {
        if (action == 11 || action == 12) {
            if ((action == 11 && actor == 0) || (action == 12 && actor == 1)) {
                return true;
            }
        }
    }
    return false;
}
