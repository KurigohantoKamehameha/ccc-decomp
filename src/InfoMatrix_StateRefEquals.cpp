#include "game/screen_state.h"
#include "game/info_matrix_funcs.h"

bool InfoMatrix_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
