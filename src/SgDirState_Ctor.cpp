#include "game/screen_state.h"
#include "game/sg_dir_state_funcs.h"

extern "C" ScreenStateFunc D_089B9FA4;

ScreenState *SgDirState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B9FA4;
    screenState->previous = D_089B9FA4;
    screenState->phase = 0;
    return screenState;
}
