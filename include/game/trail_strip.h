#ifndef GAME_TRAIL_STRIP_H
#define GAME_TRAIL_STRIP_H

#include "game/vec.h"

typedef struct TrailStrip {
    Vec3W points[32];
    int index;
    int color;
    int edgeColor;
    float width;
    int count;
} TrailStrip;

#endif
