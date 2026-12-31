#ifndef GAME_SG_FILES_H
#define GAME_SG_FILES_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct SgFiles {
    AssetBuffer general;
    AssetBuffer records;
    AssetBuffer lines;
    REF(void) text[5];
    int size[5];
} SgFiles;

#endif
