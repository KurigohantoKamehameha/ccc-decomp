#ifndef GAME_DESIGN_PARTS_H
#define GAME_DESIGN_PARTS_H

#include "game/vec.h"

enum DesignMarkerFlag {
    DESIGN_MARKER_START = 0x40
};

typedef struct DesignModel {
    int w[7];
    short instances;
    short flags;
} DesignModel;

typedef struct DesignPart {
    Vec3WA pos;
    int f10;
    float yaw;
    int f18;
    int f1C;
    int modelIndex;
    int flags;
    int pad28[2];
} DesignPart;

typedef struct DesignMarker {
    Vec3WA position;
    Vec3WA rotation;
    int f20;
    float height;
    int id;
    int flags;
    int pad30[8];
    int script;
    int pad54[3];
} DesignMarker;

#endif
