#include "game/screen_state.h"
#include "game/sg_dir_funcs.h"

void SgDir_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
