#include "game/screen_state.h"
#include "game/status_menu_funcs.h"

void StatusMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
