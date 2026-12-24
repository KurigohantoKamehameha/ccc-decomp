#include "game/enemy_id_funcs.h"

extern "C" {
int EnemyId_GetBand(int id)
{
    if (id >= 0 && id < 26) {
        return 0;
    }
    if (id >= 26 && id < 52) {
        return 1;
    }
    if (id >= 52 && id < 77) {
        return 2;
    }
    if (id >= 77 && id < 103) {
        return 3;
    }
    if (id >= 103 && id < 128) {
        return 4;
    }
    if (id >= 128 && id < 192) {
        return 5;
    }
    if (id >= 192) {
        if (id < 255) {
            return 6;
        }
    }
    return 7;
}
}
