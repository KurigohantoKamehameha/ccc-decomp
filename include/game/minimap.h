#ifndef GAME_MINIMAP_H
#define GAME_MINIMAP_H

#include "game/vec.h"

typedef struct MinimapMark {
    int kind;
    int id;
    char pad8[0x8];
    float x;
    float z;
    char pad18[0x8];
    float angle;
    int objId;
    int flagId;
    unsigned char on;
    char pad2D[0x3];
} MinimapMark;

typedef struct MinimapMarks {
    int count;
    MinimapMark *marks;
    void *offsets;
} MinimapMarks;

typedef struct Minimap {
    void *files;
    void *grid;
    void *resources;
    char padC[0x8];
    void *tiles;
    char pad18[0x8];
    void *cells;
} Minimap;

#endif
