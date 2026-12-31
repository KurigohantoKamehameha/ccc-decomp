#ifndef GAME_DUNGEON_MAP_H
#define GAME_DUNGEON_MAP_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct DungeonPartEntry {
    int state;
    char on;
    char instant;
    char pad6[0x2];
    float alpha;
    char padC[0xC];
    REF(struct DesignPart) part;
} DungeonPartEntry;

typedef struct DungeonMapGrid {
    REF(void) f0;
    char pad4[0x20];
    short width;
    short height;
    float originX;
    float originZ;
} DungeonMapGrid;

typedef struct DungeonMap {
    REF(REF(void)) models;
    REF(void) grid;
    REF(void) design;
    int flags;
    REF(void) tiles;
    REF(void) entries;
    char pad18[0x8];
    REF(void) cells;
} DungeonMap;

#endif
