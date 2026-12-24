#include "game/screen_state.h"

extern "C" MethodPtr D_089BBC50;

extern "C" ScreenState *DayEndState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BBC50;
    screenState->previous = D_089BBC50;
    screenState->phase = 0;
    return screenState;
}
