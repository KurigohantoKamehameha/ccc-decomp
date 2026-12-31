#ifndef GAME_AREA_ROUTE_H
#define GAME_AREA_ROUTE_H

#include "game/ref.h"
#include "game/vec.h"

enum AreaRouteState {
    AREA_ROUTE_LOADING,
    AREA_ROUTE_SHOWN = 10,
    AREA_ROUTE_CLOSED = 20
};

enum AreaRouteStep {
    AREA_ROUTE_START_INTRO = 10,
    AREA_ROUTE_WAITING,
    AREA_ROUTE_START_OUTRO,
    AREA_ROUTE_OUTRO
};

typedef struct Mob Mob;

typedef struct AreaRoute {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    int state;
    int step;
} AreaRoute;

#endif
