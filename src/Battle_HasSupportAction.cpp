extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_HasSupportAction(Battle *battle)
{
    int i, r = 0;
    battle->supportSide = -1;
    for (i = 0; i < 2; i++) {
        switch (battle->side[i].supportKind) {
        case 0:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].supportCategory != -1 &&
                battle->side[i].supportItem != -1)
                r = 1;
            break;
        case 1:
            if (battle->side[i].supportAction == battle->actionIdx && battle->side[i].supportSkill != -1)
                r = 1;
            break;
        }
    }
    return r;
}
}
