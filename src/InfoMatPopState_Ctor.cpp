#include "game/screen_state.h"
#include "game/info_mat_pop_state_funcs.h"

extern "C" ScreenStateFunc D_089B71F0;

ScreenState *InfoMatPopState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B71F0;
    screenState->previous = D_089B71F0;
    screenState->phase = 0;
    return screenState;
}
