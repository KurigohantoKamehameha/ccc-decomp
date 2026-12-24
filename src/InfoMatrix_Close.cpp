#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"
#include "game/info_matrix_globals.h"

void InfoMatrix_Close(void)
{
    if (g_InfoMatrix) {
        g_InfoMatrix->done = 1;
        g_InfoMatrix = 0;
    }
}
