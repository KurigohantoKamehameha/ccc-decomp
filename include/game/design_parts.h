#ifndef GAME_DESIGN_PARTS_H
#define GAME_DESIGN_PARTS_H

#include "game/vec.h"

typedef struct DesignModel {
    int w[7];
    short instances;
    short flags;
} DesignModel;

typedef struct DesignPart {
    int w[12];
} DesignPart;

typedef struct DesignMarker {
    int pad0[10];
    int id;
    int flags;
    int pad30[8];
    int script;
    int pad54[3];
} DesignMarker;

#endif
