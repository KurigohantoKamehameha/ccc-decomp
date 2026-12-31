#ifndef GAME_PALETTE_LIST_H
#define GAME_PALETTE_LIST_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct PaletteListEntry {
    REF(void) palette;
    int kind;
} PaletteListEntry;

typedef struct PaletteList {
    REF(PaletteListEntry) entries;
    int count;
} PaletteList;

#endif
