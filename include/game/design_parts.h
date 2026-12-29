#ifndef GAME_DESIGN_PARTS_H
#define GAME_DESIGN_PARTS_H

#include "game/vec.h"

// TOUCH fires on entering, BUTTON only with circle; ZONE has a script for as long as the player is inside.
enum DesignMarkerFlag {
    DESIGN_MARKER_BUTTON = 2,
    DESIGN_MARKER_TOUCH = 4,
    DESIGN_MARKER_START = 0x40,
    DESIGN_MARKER_ZONE = 0x80,
    DESIGN_MARKER_FOR_AI = 0x8000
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
