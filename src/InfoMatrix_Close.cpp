#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"

extern "C" InfoMatrix *g_InfoMatrix;

void InfoMatrix_Close(void)
{
    if (g_InfoMatrix) {
        g_InfoMatrix->done = 1;
        g_InfoMatrix = 0;
    }
}
