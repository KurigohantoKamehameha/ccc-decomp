#ifndef GAME_CAM_BANK_H
#define GAME_CAM_BANK_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct CamBank {
    REF(void) file;
    REF(void) items;
    int count;
} CamBank;

#endif
