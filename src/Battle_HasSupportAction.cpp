extern "C" {

#include "game/battle.h"
int Battle_HasSupportAction(Battle *b)
{
    int i, r = 0;
    b->supportSide = -1;
    for (i = 0; i < 2; i++) {
        switch (b->side[i].supportKind) {
        case 0:
            if (b->side[i].supportAction == b->actionIdx && b->side[i].supportCategory != -1 && b->side[i].supportItem != -1)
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
