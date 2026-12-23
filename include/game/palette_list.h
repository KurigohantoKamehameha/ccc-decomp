#ifndef GAME_PALETTE_LIST_H
#define GAME_PALETTE_LIST_H

#include "game/vec.h"

typedef struct PaletteListEntry {
    void *palette;
    int kind;
} PaletteListEntry;

typedef struct PaletteList {
    PaletteListEntry *entries;
    int count;
} PaletteList;

#endif
