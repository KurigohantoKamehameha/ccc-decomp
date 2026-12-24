#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/surface_funcs.h"

void InfoMatrixEx_UpdateSurface(InfoMatrix *matrix, void *arg1)
{
    int r0 = InfoMatrixEx_GetResourceId(matrix, (int)arg1);
    Surface_SetResource(&matrix->matrixIcon, r0);
}
