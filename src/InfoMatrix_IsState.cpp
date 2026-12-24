#include "game/screen_state.h"
#include "game/info_matrix_funcs.h"

bool InfoMatrix_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return InfoMatrix_StateRefEquals(state, &copy);
}
