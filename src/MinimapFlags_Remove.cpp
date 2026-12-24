#include "game/enemy_flag.h"
#include "game/minimap_flags_funcs.h"

extern "C" {
typedef struct EnemyFlag EnemyFlag;

extern void MinimapFlags_Remove(EnemyFlag *enemyFlag, int v)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        if ((!enemyFlag->used) && (enemyFlag->id == v)) {
            do {
            } while (0);
            enemyFlag->value = 0;
            enemyFlag->used = 0;
            do {
                return;
            } while (0);
        }
    }
}
}
