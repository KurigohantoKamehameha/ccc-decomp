#include "game/screen_state.h"
#include "game/option_menu_funcs.h"

void OptionMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
