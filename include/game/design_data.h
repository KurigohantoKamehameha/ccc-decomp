#ifndef GAME_DESIGN_DATA_H
#define GAME_DESIGN_DATA_H

#include "game/design_parts.h"

typedef struct DesignData {
    int f0;
    int modelCount;
    int partCount;
    int markerCount;
    DesignModel *models;
    DesignPart *parts;
    DesignMarker *markers;
    int f1C;
} DesignData;

#endif
