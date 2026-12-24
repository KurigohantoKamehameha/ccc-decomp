#ifndef GAME_GAUGE_H
#define GAME_GAUGE_H

#include "game/vec.h"

typedef struct Gauge {
    float x;
    float y;
    char pad8[0x8];
    float width;
    float height;
    char pad18[0x8];
    float rate;
    int image;
    int layer;
    int priority;
    int color;
    char pad34[0xC];
} Gauge;

#endif
