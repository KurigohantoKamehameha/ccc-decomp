#include "game/info_matrix.h"

extern "C" int InfoMatrixEx_GetResourceId();
extern "C" int Surface_SetResource(void *, int);

extern "C" void InfoMatrixEx_UpdateSurface(InfoMatrix *matrix, void *arg1)
{
    int r0 = InfoMatrixEx_GetResourceId();
    Surface_SetResource(((char *)&matrix->matrixIcon), r0);
}
