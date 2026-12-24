#ifndef GAME_BATTLE_MEM_H
#define GAME_BATTLE_MEM_H

typedef struct BattleMem {
    void *data;
    int size;
    int used;
    unsigned int flags;
} BattleMem;

#endif
