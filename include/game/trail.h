#ifndef GAME_TRAIL_H
#define GAME_TRAIL_H

#include "game/ref.h"
#include "game/vec.h"

enum TrailFlag {
    TRAIL_MOVED = 1,
    TRAIL_DONE = 2,
    TRAIL_SHRINKING = 4
};

typedef struct TrailSegment {
    Vec3 a;
    Vec3 b;
    float length;
    unsigned char active;
    char pad1D[0x3];
} TrailSegment;

typedef struct TrailVertex {
    Vec3 pos;
    float u;
    float v;
    unsigned char a;
    char pad15[0x3];
} TrailVertex;

typedef struct Trail {
    REF(TrailSegment) segments;
    int count;
    float length;
    signed char flags;
    char padD[0x3];
    Vec3 axis;
} Trail;

#endif
