extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_IsExtraAttackFor(int who)
{
    Battle *b = Battle_Get();
    if (b) {
        int *act = b->actions;
        int a = act[b->actionIdx];
        if (a == 7 || a == 8) {
            if ((a == 7 && who == 0) || (a == 8 && who == 1))
                return 1;
        }
    }
    return 0;
}
}
