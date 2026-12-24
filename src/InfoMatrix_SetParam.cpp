#include "game/info_matrix.h"
#include "game/state_of.h"
#include "game/info_matrix_funcs.h"

void InfoMatrix_SetParam(void *state, const InfoMatrixParams *infoMatrixParams)
{
    if (*infoMatrixParams != ((StateOf<InfoMatrixParams> *)state)->params) {
        InfoMatrixParams *params = &((StateOf<InfoMatrixParams> *)state)->params;
        *params = *infoMatrixParams;
    }
}
