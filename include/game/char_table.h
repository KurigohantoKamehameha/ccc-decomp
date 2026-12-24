#ifndef GAME_CHAR_TABLE_H
#define GAME_CHAR_TABLE_H

#include "game/vec.h"

typedef struct CharTable {
    void *entries;
    int count;
    void *vtable;
} CharTable;

#endif
