#ifndef GAME_DESIGN_DATA_H
#define GAME_DESIGN_DATA_H

#include "game/ref.h"
#include "game/design_parts.h"

typedef struct DesignData {
    int f0;
    int modelCount;
    int partCount;
    int markerCount;
    REF(DesignModel) models;
    REF(DesignPart) parts;
    REF(DesignMarker) markers;
    int f1C;
} DesignData;

#endif
