#ifndef GAME_BATTLE_MEM_H
#define GAME_BATTLE_MEM_H

#include "game/ref.h"

enum BattleMemFlag {
    BATTLE_MEM_OWNED = 1
};

typedef struct BattleMem {
    REF(void) data;
    int size;
    int used;
    unsigned int flags;
} BattleMem;

#endif
