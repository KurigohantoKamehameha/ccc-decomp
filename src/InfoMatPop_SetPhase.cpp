#include "game/screen_state.h"
#include "game/info_mat_pop_funcs.h"

void InfoMatPop_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
