#include "game/screen_state.h"
#include "game/save_menu_funcs.h"

void SaveMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
