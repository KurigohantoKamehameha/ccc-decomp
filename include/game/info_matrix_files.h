#ifndef GAME_INFO_MATRIX_FILES_H
#define GAME_INFO_MATRIX_FILES_H

#include "game/asset_buffer.h"

typedef struct InfoMatrixFiles {
    AssetBuffer records;
    void *models[8];
    void *images[8];
} InfoMatrixFiles;

#endif
