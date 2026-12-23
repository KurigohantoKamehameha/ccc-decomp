#ifndef GAME_CAM_BANK_H
#define GAME_CAM_BANK_H

#include "game/vec.h"

typedef struct CamBank {
    void *file;
    void *items;
    int count;
} CamBank;

#endif
