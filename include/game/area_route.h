#ifndef GAME_AREA_ROUTE_H
#define GAME_AREA_ROUTE_H

#include "game/vec.h"

typedef struct AreaRoute {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void *mob;
    int state;
    int step;
} AreaRoute;

#endif
