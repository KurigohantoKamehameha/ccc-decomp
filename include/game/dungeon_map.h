#ifndef GAME_DUNGEON_MAP_H
#define GAME_DUNGEON_MAP_H

#include "game/vec.h"

typedef struct DungeonPartEntry {
    int state;
    char on;
    char instant;
    char pad6[0x2];
    float alpha;
    char padC[0xC];
    struct DesignPart *part;
} DungeonPartEntry;

typedef struct DungeonMapGrid {
    void *f0;
    char pad4[0x20];
    short width;
    short height;
    float originX;
    float originZ;
} DungeonMapGrid;

typedef struct DungeonMap {
    void **models;
    void *grid;
    void *design;
    int flags;
    void *tiles;
    void *entries;
    char pad18[0x8];
    void *cells;
} DungeonMap;

#endif
