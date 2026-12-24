#include "game/battle.h"

extern int BattleUnit_IsDead(void *);
void Battle_DecideResult(Battle *battle)
{
    unsigned int flags = battle->resultFlags;
    if (flags & 1) {
        void **units = battle->units;
        if (units[0] && BattleUnit_IsDead(units[0])) {
            unsigned int status = battle->fC8;
            battle->fC0 = 1;
            battle->fC8 = status & ~1u;
        } else {
            battle->fC0 = 0;
        }
    } else if (flags & 4) {
        unsigned int status = battle->fC8;
        battle->fC0 = 2;
        battle->fC8 = status & ~1u;
    } else if (flags & 2) {
        unsigned int status = battle->fC8;
        battle->fC0 = 2;
        battle->fC8 = status & ~1u;
    } else {
        battle->fC0 = 0;
    }
}
