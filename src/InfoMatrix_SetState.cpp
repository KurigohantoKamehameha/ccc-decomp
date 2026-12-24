#include "game/screen_state.h"
#include "game/info_matrix_funcs.h"

extern "C" void InfoMatrix_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    InfoMatrix_SetStateRef(state, &copy, force);
}
