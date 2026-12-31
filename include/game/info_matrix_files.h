#ifndef GAME_INFO_MATRIX_FILES_H
#define GAME_INFO_MATRIX_FILES_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct InfoMatrixFiles {
    AssetBuffer records;
    REF(void) models[8];
    REF(void) images[8];
} InfoMatrixFiles;

#endif
