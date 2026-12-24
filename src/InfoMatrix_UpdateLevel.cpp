#include "game/info_matrix.h"

extern "C" int InfoMatrix_GetLevel(int);

extern "C" int InfoMatrix_UpdateLevel(InfoMatrix *matrix)
{
    int result = InfoMatrix_GetLevel(matrix->params.chara);
    matrix->level = result;
    return result;
}
