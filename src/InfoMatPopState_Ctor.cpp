#include "game/screen_state.h"

extern "C" MethodPtr D_089B71F0;

extern "C" ScreenState *InfoMatPopState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B71F0;
    screenState->previous = D_089B71F0;
    screenState->phase = 0;
    return screenState;
}
