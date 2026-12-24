#include "game/screen_state.h"
#include "game/info_matrix_funcs.h"

void InfoMatrix_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
