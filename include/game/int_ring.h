#ifndef GAME_INT_RING_H
#define GAME_INT_RING_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct IntRing {
    REF(int) data;
    int size;
    int index;
    int vtable;
} IntRing;

#endif
