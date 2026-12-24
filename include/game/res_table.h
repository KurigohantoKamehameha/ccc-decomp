#ifndef GAME_RES_TABLE_H
#define GAME_RES_TABLE_H

#include "game/vec.h"

typedef struct ResTableEntry {
    void *data;
    int id;
    int count;
    void *resource;
} ResTableEntry;

#endif
