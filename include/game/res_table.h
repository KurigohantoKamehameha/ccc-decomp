#ifndef GAME_RES_TABLE_H
#define GAME_RES_TABLE_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct ResTableEntry {
    REF(void) data;
    int id;
    int count;
    REF(void) resource;
} ResTableEntry;

#endif
