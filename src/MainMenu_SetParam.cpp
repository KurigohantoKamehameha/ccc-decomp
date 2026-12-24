#include "game/main_menu.h"
#include "game/state_of.h"
#include "game/main_menu_funcs.h"

void MainMenu_SetParam(void *state, const MainMenuParams *mainMenuParams)
{
    if (*mainMenuParams != ((StateOf<MainMenuParams> *)state)->params) {
        MainMenuParams *params = &((StateOf<MainMenuParams> *)state)->params;
        *params = *mainMenuParams;
    }
}
