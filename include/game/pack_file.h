#ifndef GAME_PACK_FILE_H
#define GAME_PACK_FILE_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct PackFile {
    REF(void) data;
} PackFile;

#endif
