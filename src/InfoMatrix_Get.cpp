#include "game/info_matrix_funcs.h"

extern "C" int g_InfoMatrix;

int InfoMatrix_Get(void)
{
    return g_InfoMatrix;
}
