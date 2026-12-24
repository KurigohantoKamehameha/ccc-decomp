#include "game/enemy_flag.h"

extern "C" {

bool MinimapFlags_Get(EnemyFlag *e, int id, unsigned char *out)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (e[i].used == 1 && e[i].id == id) {
            *out = e[i].value;
            return 1;
        }
    }
    return 0;
}
}
