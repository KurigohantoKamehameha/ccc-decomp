#ifndef GAME_MOTION_DATA_H
#define GAME_MOTION_DATA_H

#include "game/ref.h"
#include "game/vec.h"

enum MotionDataFlag {
    MOTION_DATA_FOUR_TRACKS = 4,
    MOTION_DATA_RELOCATED = 8
};

typedef struct MotionPart {
    char pad00[0x28];
    short id;
    char pad2A[0x16];
    int positions;
    int rotations;
    int scales;
    int d;
} MotionPart;

typedef struct MotionData {
    int frames;
    int partCount;
    float step;
    REF(MotionPart) parts;
    unsigned int flags;
    float length;
} MotionData;

#endif
