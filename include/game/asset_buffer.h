#ifndef GAME_ASSET_BUFFER_H
#define GAME_ASSET_BUFFER_H

#include "game/ref.h"

typedef struct AssetBuffer {
    REF(void) data;
    unsigned int size;
} AssetBuffer;

#endif
