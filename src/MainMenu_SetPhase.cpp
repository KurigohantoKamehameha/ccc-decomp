#include "game/screen_state.h"
#include "game/main_menu_funcs.h"

void MainMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
