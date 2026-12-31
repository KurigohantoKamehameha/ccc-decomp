#ifndef GAME_PART_ID_H
#define GAME_PART_ID_H

#include "game/ref.h"

typedef struct PartId {
    REF(const char) name;
    int id;
} PartId;

#endif
