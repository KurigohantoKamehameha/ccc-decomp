#include "game/enemy_flag.h"

extern "C" {

typedef struct EnemyFlag EnemyFlag;

extern void MinimapFlags_Add(EnemyFlag *enemyFlag, int v, unsigned char b)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        if (!enemyFlag->used) {
            enemyFlag->id = v;
            enemyFlag->value = b;
            enemyFlag->used = 1;
            do {
            } while (0);
            return;
        }
    }
}
}
