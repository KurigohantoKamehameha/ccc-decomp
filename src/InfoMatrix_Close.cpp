#include "game/info_matrix.h"

extern "C" InfoMatrix *g_InfoMatrix;

extern "C" void InfoMatrix_Close(void)
{
    if (g_InfoMatrix) {
        g_InfoMatrix->done = 1;
        g_InfoMatrix = 0;
    }
}
