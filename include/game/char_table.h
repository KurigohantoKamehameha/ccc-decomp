#ifndef GAME_CHAR_TABLE_H
#define GAME_CHAR_TABLE_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct CharTableRow {
    REF(void) data;
    int count;
} CharTableRow;

typedef struct CharTable {
    REF(CharTableRow) entries;
    int count;
    REF(void) vtable;
} CharTable;

#endif
