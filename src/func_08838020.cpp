extern "C" {

#include "game/battle.h"
int func_08838020(Battle *b)
{
    int i, r = 0;
    b->f35C = -1;
    for (i = 0; i < 2; i++) {
        switch (b->side[i].fFC) {
        case 0:
            if (b->side[i].fF8 == b->actionIdx && b->side[i].f100 != -1 && b->side[i].f104 != -1)
                r = 1;
            break;
        case 1:
            if (b->side[i].fF8 == b->actionIdx && b->side[i].f108 != -1)
                r = 1;
            break;
        }
    }
    return r;
}

}
