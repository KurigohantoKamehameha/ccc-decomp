#include "game/info_matrix.h"

extern "C" char InfoMatrix_Unload_method[];
extern "C" int InfoMatrix_SetState(void *, void *, int);

extern "C" int InfoMatrix_UpdateClose(InfoMatrix *matrix)
{
    int result = InfoMatrix_SetState(((char *)&matrix->state), (&InfoMatrix_Unload_method), 0);
    return result;
}
