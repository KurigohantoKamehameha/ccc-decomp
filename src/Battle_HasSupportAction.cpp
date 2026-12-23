extern "C" {

#include "game/battle.h"
int Battle_HasSupportAction(Battle *b)
{
    int i, r = 0;
    b->f35C = -1;
    for (i = 0; i < 2; i++) {
        switch (b->side[i].supportKind) {
        case 0:
            if (b->side[i].supportAction == b->actionIdx && b->side[i].f100 != -1 && b->side[i].f104 != -1)
                r = 1;
            break;
        case 1:
            if (b->side[i].supportAction == b->actionIdx && b->side[i].supportSkill != -1)
                r = 1;
            break;
        }
    }
    return r;
}

}
