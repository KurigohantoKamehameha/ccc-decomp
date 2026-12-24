#include "game/main_menu.h"
#include "game/state_of.h"

extern "C" void MainMenu_SetParam(StateOf<MainMenuParams> *state, const MainMenuParams *v)
{
    if (*v != state->params) {
        MainMenuParams *params = &state->params;
        *params = *v;
    }
}
