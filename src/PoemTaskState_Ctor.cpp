#include "game/screen_state.h"

extern "C" MethodPtr D_089BD664;

extern "C" ScreenState *PoemTaskState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BD664;
    screenState->previous = D_089BD664;
    screenState->phase = 0;
    return screenState;
}
