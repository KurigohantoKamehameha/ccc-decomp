#include "game/info_matrix.h"
#include "game/state_of.h"

extern "C" void InfoMatrix_SetParam(StateOf<InfoMatrixParams> *state, const InfoMatrixParams *v)
{
    if (*v != state->params) {
        InfoMatrixParams *params = &state->params;
        *params = *v;
    }
}
