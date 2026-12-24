#include "game/screen_state.h"

extern "C" MethodPtr D_089B9FA4;

extern "C" ScreenState *SgDirState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B9FA4;
    screenState->previous = D_089B9FA4;
    screenState->phase = 0;
    return screenState;
}
