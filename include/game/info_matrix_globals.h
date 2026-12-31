#ifndef GAME_INFO_MATRIX_GLOBALS_H
#define GAME_INFO_MATRIX_GLOBALS_H

#include "game/ref.h"
#include "game/info_matrix_files.h"
#include "game/vec_copy.h"

typedef struct InfoMatrix InfoMatrix;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(InfoMatrix) g_InfoMatrix;
extern InfoMatrixFiles g_InfoMatrixFiles;
extern Pos2 g_InfoMatrixTextSize;
extern char InfoMatrix_vtable[];
#ifdef __cplusplus
}
#endif

#endif
