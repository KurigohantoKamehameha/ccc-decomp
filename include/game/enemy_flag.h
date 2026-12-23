#ifndef GAME_ENEMY_FLAG_H
#define GAME_ENEMY_FLAG_H

#include "game/vec.h"

typedef struct EnemyFlag {
    int id;
    unsigned char value;
    unsigned char used;
    char pad6[0x2];
} EnemyFlag;

#endif
