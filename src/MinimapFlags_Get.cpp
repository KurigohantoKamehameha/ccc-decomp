#include "game/enemy_flag.h"
#include "game/minimap_flags_funcs.h"

extern "C" {
bool MinimapFlags_Get(EnemyFlag *enemyFlag, int id, unsigned char *out)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (enemyFlag[i].used == 1 && enemyFlag[i].id == id) {
            *out = enemyFlag[i].value;
            return 1;
        }
    }
    return 0;
}
}
