#include "game/screen_state.h"
#include "game/day_end_state_funcs.h"

extern "C" ScreenStateFunc D_089BBC50;

ScreenState *DayEndState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BBC50;
    screenState->previous = D_089BBC50;
    screenState->phase = 0;
    return screenState;
}
