#include "game/screen_state.h"
#include "game/svt_select_funcs.h"

void SvtSelect_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
