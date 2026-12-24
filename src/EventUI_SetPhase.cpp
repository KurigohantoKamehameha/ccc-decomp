#include "game/screen_state.h"
#include "game/event_ui_funcs.h"

void EventUI_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
