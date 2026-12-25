#ifndef GAME_CHAR_TABLE_H
#define GAME_CHAR_TABLE_H

#include "game/vec.h"

typedef struct CharTableRow {
    void *data;
    int count;
} CharTableRow;

typedef struct CharTable {
    CharTableRow *entries;
    int count;
    void *vtable;
} CharTable;

#endif
