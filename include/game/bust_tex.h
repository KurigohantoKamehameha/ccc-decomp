#ifndef GAME_BUST_TEX_H
#define GAME_BUST_TEX_H

#include "game/ref.h"

typedef struct BustName {
    int id;
    REF(const char) name;
    int x;
} BustName;

#endif
