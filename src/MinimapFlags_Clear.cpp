#include "game/enemy_flag.h"

extern "C" void MinimapFlags_Clear(EnemyFlag *enemyFlag)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        enemyFlag->id = -1;
        enemyFlag->value = 0;
        enemyFlag->used = 0;
    }
}
