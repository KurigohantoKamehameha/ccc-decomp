#ifndef GAME_DESIGN_DATA_H
#define GAME_DESIGN_DATA_H

#include "game/vec.h"

typedef struct DesignData {
    int f0;
    int modelCount;
    int partCount;
    int markerCount;
    void *models;
    void *parts;
    void *markers;
} DesignData;

#endif
