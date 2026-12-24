#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"

int InfoMatrix_UpdateLevel(InfoMatrix *matrix)
{
    int result = InfoMatrix_GetLevel(matrix->params.chara);
    matrix->level = result;
    return result;
}
