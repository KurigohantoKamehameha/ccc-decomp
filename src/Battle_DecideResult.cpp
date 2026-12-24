#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
void Battle_DecideResult(Battle *battle)
{
    unsigned int flags = battle->resultFlags;
    if (flags & 1) {
        void **units = (void **)battle->units;
        if (units[0] && BattleUnit_IsDead((BattleUnit *)units[0])) {
            unsigned int status = battle->perfectFlags;
            battle->outcome = 1;
            battle->perfectFlags = status & ~1u;
        } else {
            battle->outcome = 0;
        }
    } else if (flags & 4) {
        unsigned int status = battle->perfectFlags;
        battle->outcome = 2;
        battle->perfectFlags = status & ~1u;
    } else if (flags & 2) {
        unsigned int status = battle->perfectFlags;
        battle->outcome = 2;
        battle->perfectFlags = status & ~1u;
    } else {
        battle->outcome = 0;
    }
}
}
