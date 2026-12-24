#include "game/screen_state.h"

extern "C" void EventUI_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
